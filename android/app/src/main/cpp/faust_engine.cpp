// son-net Faust native engine (route i: own Oboe stream + generated Faust C++).
//
// - One Oboe output stream (stereo, float, conservative: PerformanceMode::None,
//   SharingMode::Shared, 256 frames per data callback, 2048-frame capacity).
// - Per-instrument voice pools, each voice one generated Faust DSP instance:
//     instrument 0 = bar       (faust/ble_bar2.dsp)          8 voices
//     instrument 1 = membrane  (faust/cell_membrane.dsp)     4 voices
//     instrument 2 = classic   (faust/classic_fm.dsp, interim FM bell; was
//                               classic_ping.dsp)             4 voices
//   Voices are allocated and init(sr)'d on the JNI thread while the stream is
//   stopped. compute() runs ONLY in onAudioReady on the Oboe audio thread.
// - JNI thread -> audio thread communication is ONE single-producer /
//   single-consumer lock-free ring of fixed-size POD events (noteOn, gains,
//   params). No allocations, locks, logging or JNI calls in the callback.
// - Voice steal = oldest active voice in that instrument's pool; every new note
//   starts with a 5 ms linear attack envelope from zero, so reusing a voice
//   never produces a discontinuity. stop() fades the master output to zero over
//   80 ms before stopping/closing the stream.
// - Per-source instrument assignment lives on the Dart side in
//   lib/engine/faust_engine.dart (`FaustEngine.sourceInstrument` table,
//   documented in faust/INTEGRATION.md). This native layer just receives an
//   instrument id (0..2) and a source id (0..4, for per-source gain/counters).
// - Output is hard-limited to +/-0.95 as the last safety stage; master gain and
//   per-source gains are clamped to 0..2 (0 = silent).
#include <jni.h>
#include <android/log.h>
#include <oboe/Oboe.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <memory>
#include <mutex>
#include <thread>

#include "faust_voice.h"

#define LOG_TAG_F "SonNetFaust"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG_F, __VA_ARGS__)

namespace {

// Instrument ids (must match lib/engine/faust_engine.dart kInstrument*).
constexpr int kInstrBar = 0;
constexpr int kInstrMembrane = 1;
constexpr int kInstrClassic = 2;
constexpr int kNumInstruments = 3;
constexpr int kVoicesPerInstr[kNumInstruments] = {8, 4, 4};
constexpr int kTotalVoices = 16;

// Source ids (0..3 match Dart SourceId index order ble, wifi, classic, cell; 4 = neutral).
constexpr int kNumSources = 5;
constexpr int kSourceWifi = 1;
constexpr int kSourceCell = 3;
constexpr int kSourceNeutral = 4;
constexpr int kNumPartials = 32;
// Host-side one-pole parameter glide for the continuous cell pulsar drone
// (f0/formants/gains/level), in seconds. Smooths tower/strength changes and
// fades on select/off without touching the v3 .dsp source.
constexpr float kPulsarSmoothTau = 1.5f;

// DSP slider defaults that the wrapper sets per note (same values as the .dsp
// defaults / faust/NOTES.md render presets).
constexpr float kBaseDecay[kNumInstruments] = {0.9f, 2.5f, 0.9f};
// Classic FM uses the ble2_fm lab default gain 0.8 (single-strike peak ~0.675,
// like the BLE bar; ping was 0.6). Bar 0.8, membrane 0.8.
constexpr float kBaseGain[kNumInstruments] = {0.8f, 0.8f, 0.8f};
// Classic FM constants (not UI): modulator ratio 3.5 (inharmonic bell) and
// index-envelope T60 as a fraction of decay 0.35 (lab index-high preset).
constexpr float kClassicFmRatio = 3.5f;
constexpr float kClassicFmModDecay = 0.35f;
constexpr float kAttackSeconds = 0.005f;
constexpr float kStopFadeSeconds = 0.080f;
// Membrane strikes were much quieter than BLE bars (user ear feedback);
// raise the membrane voice trim default ~1.6x (+4.1 dB). Bar/classic stay
// 1.0; setSourceGain(cell) and the Cell gain slider still apply on top.
constexpr float kMembraneTrimDefault = 1.6f;

enum EventType : uint8_t {
    EV_NOTE_ON = 1,
    EV_SET_MASTER_GAIN = 2,
    EV_SET_SOURCE_GAIN = 3,
    EV_SET_PARAM = 4,
    EV_ALL_NOTES_OFF = 5,
    EV_CELL_PULSAR = 6,
};

// Param ids for EV_SET_PARAM (must match Kotlin FaustPlugin name mapping).
constexpr int kParamBrightness = 0;    // default brightness for new notes (0..1)
constexpr int kParamClassicLp = 1;     // classic FM post lowpass outLP Hz (200..5000)
constexpr int kParamDecayScale = 2;    // global decay multiplier (0.25..2)
constexpr int kParamTrimBar = 3;       // per-instrument gain trim (0..2)
constexpr int kParamTrimMembrane = 4;
constexpr int kParamTrimClassic = 5;
constexpr int kParamBarMaterial = 6;   // ble_bar2 material: 0 marimba, 1 vibraphone, 2 metal
constexpr int kParamWifiHeadroom = 7;  // wifi_additive equal-power headroom (0.1..1)
constexpr int kParamWifiBrightness = 8; // wifi_additive post LP Hz (100..20000)
constexpr int kParamPulsarExciter = 9;   // pulsar exciter: 0 wide pulse, 1 granular, 2 near-additive
constexpr int kParamPulsarQ = 10;        // pulsar formant Q (1..40)
constexpr int kParamPulsarNoiseMix = 11; // pulsar breath/static noise (0..1)
constexpr int kParamPulsarPulseWidth = 12; // pulsar exciter-0 duty (0.05..0.60)
constexpr int kParamPulsarOutLP = 13;    // pulsar post lowpass Hz (300..12000)

struct Event {
    uint8_t type = 0;
    uint8_t instrument = 0;
    uint8_t source = 0;
    uint8_t pad = 0;
    int32_t paramId = 0;
    float freq = 0.0f;
    float velocity = 0.0f;
    float decayScale = 1.0f;
    float brightness = 0.6f;
    float value = 0.0f;
    // EV_CELL_PULSAR payload: [f0, f1, f2, f3, g1, g2, g3, level] (instrument
    // byte carries active 1/0). Pulsar tone controls (exciter/q/noiseMix/
    // pulseWidth/outLP) arrive separately as EV_SET_PARAM ids 9..13.
    float aux[8] = {};
};

// Single-producer / single-consumer lock-free ring (JNI thread -> audio thread).
class SpscRing {
public:
    static constexpr uint32_t kCapacity = 256;

    bool push(const Event& e) {
        const uint32_t h = head_.load(std::memory_order_relaxed);
        const uint32_t t = tail_.load(std::memory_order_acquire);
        if (h - t >= kCapacity) return false;
        buf_[h % kCapacity] = e;
        head_.store(h + 1, std::memory_order_release);
        return true;
    }

    bool pop(Event& out) {
        const uint32_t t = tail_.load(std::memory_order_relaxed);
        const uint32_t h = head_.load(std::memory_order_acquire);
        if (t == h) return false;
        out = buf_[t % kCapacity];
        tail_.store(t + 1, std::memory_order_release);
        return true;
    }

private:
    Event buf_[kCapacity];
    std::atomic<uint32_t> head_{0};
    std::atomic<uint32_t> tail_{0};
};

struct Voice {
    std::unique_ptr<FaustVoice> dsp;
    int instrument = 0;
    int source = kSourceNeutral;
    bool active = false;
    uint64_t seq = 0;
    float velocity = 0.0f;
    float env = 0.0f;
    float attackInc = 1.0f;
    int remainingFrames = 0;
    bool needGateReset = false;

    // Cached control zones (resolved once before the stream starts).
    FAUSTFLOAT* pFreq = nullptr;
    FAUSTFLOAT* pDecay = nullptr;
    FAUSTFLOAT* pBright = nullptr;
    FAUSTFLOAT* pGain = nullptr;
    FAUSTFLOAT* pGate = nullptr;
    FAUSTFLOAT* pLp = nullptr;  // classic FM outLP zone
    FAUSTFLOAT* pMaterial = nullptr;  // bar only (ble_bar2 material)
    FAUSTFLOAT* pRatio = nullptr;  // classic FM only (fixed host constant 3.5)
    FAUSTFLOAT* pModDecay = nullptr;  // classic FM only (fixed host constant 0.35)
};

class FaustEngine : public oboe::AudioStreamCallback {
public:
    FaustEngine() = default;

    bool init() {
        LOGI("init ok=true engine=faust");
        return true;
    }

    bool start() {
        std::lock_guard<std::mutex> lock(apiMutex_);
        if (running_.load()) return true;
        if (!voicesAllocated_) allocateVoices();

        // Audio-thread-side defaults (queued ring events apply on the first callback).
        masterGain_ = 0.8f;
        for (int i = 0; i < kNumSources; ++i) sourceGain_[i] = 1.0f;
        brightnessDefault_ = 0.6f;
        classicLp_ = 1200.0f;  // classic FM outLP default (app pushes persisted value)
        decayScaleGlobal_ = 1.0f;
        barMaterial_ = 0.0f;
        trim_[kInstrBar] = 1.0f;
        trim_[kInstrMembrane] = kMembraneTrimDefault;
        trim_[kInstrClassic] = 1.0f;
        seq_ = 0;
        activeVoices_.store(0);
        wifiPeak_.store(0.0f);
        membranePeak_.store(0.0f);
        pulsarPeak_.store(0.0f);
        stopRequested_.store(false);
        fadeDone_.store(false);
        fadingOut_ = false;
        fadeGain_ = 1.0f;
        for (int i = 0; i < kTotalVoices; ++i) {
            Voice& v = voices_[i];
            v.active = false;
            v.env = 0.0f;
            v.remainingFrames = 0;
            v.needGateReset = false;
        }

        oboe::AudioStreamBuilder builder;
        builder.setDirection(oboe::Direction::Output)
            ->setPerformanceMode(oboe::PerformanceMode::None)
            ->setSharingMode(oboe::SharingMode::Shared)
            ->setFormat(oboe::AudioFormat::Float)
            ->setChannelCount(2)
            ->setSampleRate(48000)
            ->setFramesPerDataCallback(256)
            ->setBufferCapacityInFrames(2048)
            ->setCallback(this);

        std::shared_ptr<oboe::AudioStream> stream;
        const oboe::Result openResult = builder.openStream(stream);
        if (openResult != oboe::Result::OK || !stream) {
            LOGI("error=openStream %s", oboe::convertToText(openResult));
            return false;
        }
        const int sr = stream->getSampleRate();
        if (sr <= 0) {
            LOGI("error=invalidSampleRate sr=%d", sr);
            stream->close();
            return false;
        }
        sampleRate_.store(sr);
        attackInc_ = 1.0f / std::max(1.0f, kAttackSeconds * (float)sr);
        stopFadeDec_ = 1.0f / std::max(1.0f, kStopFadeSeconds * (float)sr);

        // Stream is not started yet: safe to init/clear all voices on this thread.
        for (int i = 0; i < kTotalVoices; ++i) {
            voices_[i].dsp->init(sr);
            *voices_[i].pGate = 0.0f;
        }
        for (int i = 0; i < kTotalVoices; ++i) {
            *voices_[i].pFreq = 220.0f;
            *voices_[i].pBright = brightnessDefault_;
            *voices_[i].pGain = kBaseGain[voices_[i].instrument];
            *voices_[i].pDecay = kBaseDecay[voices_[i].instrument];
            if (voices_[i].pLp != nullptr) *voices_[i].pLp = classicLp_;
            if (voices_[i].pMaterial != nullptr) *voices_[i].pMaterial = 0.0f;
            if (voices_[i].pRatio != nullptr) *voices_[i].pRatio = kClassicFmRatio;
            if (voices_[i].pModDecay != nullptr) *voices_[i].pModDecay = kClassicFmModDecay;
        }
        // Continuous WiFi additive chord: init resets all 32 partial freqs/gains to 0
        // (silent), smooth=3 s, brightness=12 kHz, norm=1, gain=1. Dart pushes the
        // current Mapper targets right after start (smooth fade-in).
        if (wifiZonesOk_) {
            wifiDsp_->init(sr);
            *wifiBrightZone_ = 12000.0f;  // effectively off for partials <= 1.8 kHz
            *wifiNormZone_ = 1.0f;        // Mapper.partialTargets already normalises gains
            *wifiGainZone_ = 1.0f;
            *wifiSmoothZone_ = 3.0f;
            *wifiHeadroomZone_ = 0.5f;
        }
        // Continuous cell pulsar drone: v3 DSP defaults (exciter 2 near-additive,
        // q 5, noiseMix 0, pulseWidth 0.40, outLP 1200), gain=0 / inactive until
        // AppState sends persisted settings (setParam pulsar* ids 9..13) and
        // targets; nothing is forced over the persisted values.
        pulsarActiveTarget_ = false;
        pulsarTargetF0_ = pulsarCurF0_ = 65.0f;
        pulsarTargetF1_ = pulsarCurF1_ = 650.0f;
        pulsarTargetF2_ = pulsarCurF2_ = 970.5f;
        pulsarTargetF3_ = pulsarCurF3_ = 2172.6f;
        pulsarTargetG1_ = pulsarCurG1_ = 1.0f;
        pulsarTargetG2_ = pulsarCurG2_ = 0.55f;
        pulsarTargetG3_ = pulsarCurG3_ = 0.25f;
        pulsarTargetLevel_ = pulsarCurLevel_ = 0.0f;
        pulsarTargetExciter_ = pulsarCurExciter_ = 2.0f;
        pulsarTargetQ_ = pulsarCurQ_ = 5.0f;
        pulsarTargetNoiseMix_ = pulsarCurNoiseMix_ = 0.0f;
        pulsarTargetPulseWidth_ = pulsarCurPulseWidth_ = 0.40f;
        pulsarTargetOutLP_ = pulsarCurOutLP_ = 1200.0f;
        pulsarCfgExciter_.store(pulsarTargetExciter_, std::memory_order_relaxed);
        pulsarCfgQ_.store(pulsarTargetQ_, std::memory_order_relaxed);
        pulsarCfgNoiseMix_.store(pulsarTargetNoiseMix_, std::memory_order_relaxed);
        pulsarCfgPulseWidth_.store(pulsarTargetPulseWidth_, std::memory_order_relaxed);
        pulsarCfgOutLP_.store(pulsarTargetOutLP_, std::memory_order_relaxed);
        pulsarPeak_.store(0.0f);
        if (pulsarZonesOk_) {
            pulsarDsp_->init(sr);
            *pulsarF0Zone_ = pulsarCurF0_;
            *pulsarF1Zone_ = pulsarCurF1_;
            *pulsarF2Zone_ = pulsarCurF2_;
            *pulsarF3Zone_ = pulsarCurF3_;
            *pulsarG1Zone_ = pulsarCurG1_;
            *pulsarG2Zone_ = pulsarCurG2_;
            *pulsarG3Zone_ = pulsarCurG3_;
            *pulsarGainZone_ = 0.0f;
            *pulsarQZone_ = pulsarCurQ_;
            *pulsarNoiseMixZone_ = pulsarCurNoiseMix_;
            *pulsarExciterZone_ = pulsarCurExciter_;
            *pulsarPulseWidthZone_ = pulsarCurPulseWidth_;
            *pulsarOutLPZone_ = pulsarCurOutLP_;
        }

        const oboe::Result startResult = stream->requestStart();
        if (startResult != oboe::Result::OK) {
            LOGI("error=requestStart %s", oboe::convertToText(startResult));
            stream->close();
            return false;
        }
        stream_ = stream;
        running_.store(true);
        LOGI("streamStarted sr=%d framesPerCallback=256 bufferCapacity=2048 voices=%d"
             " bar=8 membrane=4 classic=4 performance=none sharing=shared",
             sr, kTotalVoices);
        return true;
    }

    void stop() {
        std::lock_guard<std::mutex> lock(apiMutex_);
        if (!stream_) {
            running_.store(false);
            activeVoices_.store(0);
            return;
        }
        if (running_.load()) {
            stopRequested_.store(true);
            // Wait up to 200 ms for the audio callback to fade out (80 ms ramp).
            for (int i = 0; i < 40 && !fadeDone_.load(); ++i) {
                std::this_thread::sleep_for(std::chrono::milliseconds(5));
            }
            stream_->requestStop();
            stream_->close();
        }
        stream_.reset();
        running_.store(false);
        stopRequested_.store(false);
        fadeDone_.store(false);
        fadingOut_ = false;
        fadeGain_ = 1.0f;
        if (voicesAllocated_) {
            for (int i = 0; i < kTotalVoices; ++i) {
                voices_[i].active = false;
                voices_[i].needGateReset = false;
                *voices_[i].pGate = 0.0f;
            }
            if (wifiZonesOk_) {
                for (int i = 0; i < kNumPartials; ++i) *wifiGainZones_[i] = 0.0f;
                *wifiSmoothZone_ = 3.0f;
            }
            if (pulsarZonesOk_) {
                *pulsarGainZone_ = 0.0f;
            }
        }
        pulsarActiveTarget_ = false;
        pulsarTargetLevel_ = 0.0f;
        pulsarCurLevel_ = 0.0f;
        activeVoices_.store(0);
        wifiPeak_.store(0.0f);
        membranePeak_.store(0.0f);
        pulsarPeak_.store(0.0f);
        LOGI("streamStopped voices=0 partials=0 pulsar=0");
    }

    bool noteOn(int instrument, int source, float freq, float velocity, float decayScale, float brightness) {
        if (instrument < 0 || instrument >= kNumInstruments) return false;
        Event e;
        e.type = EV_NOTE_ON;
        e.instrument = (uint8_t)instrument;
        e.source = (uint8_t)std::clamp(source, 0, kNumSources - 1);
        e.freq = freq;
        e.velocity = velocity;
        e.decayScale = decayScale;
        e.brightness = brightness;
        if (!ring_.push(e)) {
            ringDropped_.fetch_add(1);
            return false;
        }
        return true;
    }

    bool setMasterGain(float gain) {
        Event e;
        e.type = EV_SET_MASTER_GAIN;
        e.value = gain;
        if (!ring_.push(e)) { ringDropped_.fetch_add(1); return false; }
        return true;
    }

    bool setSourceGain(int source, float gain) {
        Event e;
        e.type = EV_SET_SOURCE_GAIN;
        e.source = (uint8_t)std::clamp(source, 0, kNumSources - 1);
        e.value = gain;
        if (!ring_.push(e)) { ringDropped_.fetch_add(1); return false; }
        return true;
    }

    bool setParam(int paramId, float value) {
        Event e;
        e.type = EV_SET_PARAM;
        e.paramId = paramId;
        e.value = value;
        if (!ring_.push(e)) { ringDropped_.fetch_add(1); return false; }
        return true;
    }

    void getAllNotesOff() {
        Event e;
        e.type = EV_ALL_NOTES_OFF;
        if (!ring_.push(e)) ringDropped_.fetch_add(1);
    }

    // Cell pulsar target update (JNI thread). The audio thread ramps all pulsar
    // params toward their targets with tau = kPulsarSmoothTau (1.5 s); active
    // false sets the level target to 0 so the drone fades out smoothly. The
    // DSP compute() is skipped while inactive and the smoothed level is ~0.
    bool setCellPulsar(bool active, float f0, float f1, float f2, float f3,
                       float g1, float g2, float g3, float level) {
        Event e;
        e.type = EV_CELL_PULSAR;
        e.instrument = active ? 1 : 0;
        e.aux[0] = f0;
        e.aux[1] = f1;
        e.aux[2] = f2;
        e.aux[3] = f3;
        e.aux[4] = g1;
        e.aux[5] = g2;
        e.aux[6] = g3;
        e.aux[7] = active ? level : 0.0f;
        if (!ring_.push(e)) {
            ringDropped_.fetch_add(1);
            return false;
        }
        return true;
    }

    // WiFi additive chord targets from the JNI thread. Zone floats are plain
    // 32-bit stores (no tearing on ARM); the generated compute() snapshots each
    // control once per block, and the in-DSP si.smooth (tau = smooth seconds)
    // glides/crossfades every freq/gain change. This is a 36-float batch write;
    // an audio block that starts mid-batch is unaffected audibly because these
    // are target values behind smoothers, not instantaneous levels.
    bool updateWifiPartials(const float freqs[kNumPartials], const float gains[kNumPartials], float smoothSec) {
        std::lock_guard<std::mutex> lock(apiMutex_);
        if (!wifiDsp_ || !wifiZonesOk_) return false;
        const float sm = std::isfinite(smoothSec) ? smoothSec : 3.0f;
        *wifiSmoothZone_ = std::clamp(sm, 0.01f, 10.0f);
        for (int i = 0; i < kNumPartials; ++i) {
            const float f = (std::isfinite(freqs[i]) && freqs[i] > 0.0f)
                ? std::clamp(freqs[i], 0.0f, 4000.0f) : 0.0f;
            const float g = std::isfinite(gains[i]) ? std::clamp(gains[i], 0.0f, 1.0f) : 0.0f;
            *wifiFreqZones_[i] = f;
            *wifiGainZones_[i] = g;
        }
        return true;
    }

    // Native readback (length 67): [0]=active slots (gain > 0.0005),
    // [1]=sum of gains, [2]=smooth seconds, [3..34]=freqs, [35..66]=gains.
    static constexpr int kWifiReadbackLen = 3 + 2 * kNumPartials;
    void getWifiPartials(float out[kWifiReadbackLen]) {
        std::lock_guard<std::mutex> lock(apiMutex_);
        for (int i = 0; i < kWifiReadbackLen; ++i) out[i] = 0.0f;
        if (!wifiDsp_ || !wifiZonesOk_ || !running_.load()) return;
        out[2] = static_cast<float>(*wifiSmoothZone_);
        int slots = 0;
        float sum = 0.0f;
        for (int i = 0; i < kNumPartials; ++i) {
            const float f = static_cast<float>(*wifiFreqZones_[i]);
            const float g = static_cast<float>(*wifiGainZones_[i]);
            out[3 + i] = f;
            out[3 + kNumPartials + i] = g;
            if (g > 0.0005f) ++slots;
            sum += g;
        }
        out[0] = static_cast<float>(slots);
        out[1] = sum;
    }

    // Fills `out` (length 17): running, sampleRate, activeVoices, notesPlayed,
    // notesBar, notesMembrane, notesClassic, stolen, ringDropped,
    // wifiPeakMicro, pulsarPeakMicro, membranePeakMicro (contribution peaks
    // abs since last poll * 1e6; reading via getStats resets all three),
    // pulsarCfg {exciter,q,noiseMix,pulseWidth,outLP} * 1e3 (last applied
    // setParam targets; native readback proof).
    void getStats(jlong out[17]) {
        out[0] = running_.load() ? 1 : 0;
        out[1] = sampleRate_.load();
        out[2] = activeVoices_.load();
        out[3] = notesPlayed_.load();
        out[4] = notesBar_.load();
        out[5] = notesMembrane_.load();
        out[6] = notesClassic_.load();
        out[7] = stolen_.load();
        out[8] = ringDropped_.load();
        const float peak = wifiPeak_.exchange(0.0f);
        const float ppeak = pulsarPeak_.exchange(0.0f);
        const float mpeak = membranePeak_.exchange(0.0f);
        out[9] = static_cast<jlong>(peak * 1000000.0f);
        out[10] = static_cast<jlong>(ppeak * 1000000.0f);
        out[11] = static_cast<jlong>(mpeak * 1000000.0f);
        out[12] = static_cast<jlong>(pulsarCfgExciter_.load() * 1000.0f + 0.5f);
        out[13] = static_cast<jlong>(pulsarCfgQ_.load() * 1000.0f + 0.5f);
        out[14] = static_cast<jlong>(pulsarCfgNoiseMix_.load() * 1000.0f + 0.5f);
        out[15] = static_cast<jlong>(pulsarCfgPulseWidth_.load() * 1000.0f + 0.5f);
        out[16] = static_cast<jlong>(pulsarCfgOutLP_.load() * 1000.0f + 0.5f);
    }

    // ---------------- Oboe audio callback (audio thread only) ----------------
    oboe::DataCallbackResult onAudioReady(oboe::AudioStream* stream, void* audioData, int32_t numFrames) override {
        float* out = static_cast<float*>(audioData);
        const int channels = stream ? stream->getChannelCount() : 2;
        if (channels <= 0) return oboe::DataCallbackResult::Continue;
        for (int i = 0; i < numFrames * channels; ++i) out[i] = 0.0f;
        if (fadeDone_.load(std::memory_order_relaxed)) return oboe::DataCallbackResult::Continue;

        processEvents();
        if (stopRequested_.load(std::memory_order_acquire)) fadingOut_ = true;

        float outFade = fadeGain_;
        float mix[256];
        float tmp[256];
        int done = 0;
        while (done < numFrames) {
            int n = numFrames - done;
            if (n > 256) n = 256;
            for (int i = 0; i < n; ++i) mix[i] = 0.0f;

            for (int vi = 0; vi < kTotalVoices; ++vi) {
                Voice& v = voices_[vi];
                if (!v.active) continue;
                v.dsp->compute(n, tmp);
                const float vg = v.velocity * sourceGain_[v.source] * trim_[v.instrument];
                const bool meterMem = (v.instrument == kInstrMembrane);
                float memPeak = meterMem ? membranePeak_.load(std::memory_order_relaxed) : 0.0f;
                if (v.env < 1.0f) {
                    const float inc = v.attackInc;
                    for (int i = 0; i < n; ++i) {
                        v.env += inc;
                        if (v.env > 1.0f) v.env = 1.0f;
                        const float s = tmp[i] * vg * v.env;
                        mix[i] += s;
                        if (meterMem) {
                            const float a = std::fabs(s * masterGain_);
                            if (a > memPeak) memPeak = a;
                        }
                    }
                } else {
                    for (int i = 0; i < n; ++i) {
                        const float s = tmp[i] * vg;
                        mix[i] += s;
                        if (meterMem) {
                            const float a = std::fabs(s * masterGain_);
                            if (a > memPeak) memPeak = a;
                        }
                    }
                }
                if (meterMem) membranePeak_.store(memPeak, std::memory_order_relaxed);
                if (v.needGateReset) {
                    // Gate was high for this first compute block; drop it so the
                    // next note's rising edge fires again.
                    *v.pGate = 0.0f;
                    v.needGateReset = false;
                }
                v.remainingFrames -= n;
                if (v.remainingFrames <= 0) v.active = false;
            }

            // Continuous WiFi additive chord (always computed so its smoothers
            // and oscillator phases advance), scaled live by the WiFi source gain.
            if (wifiZonesOk_) {
                wifiDsp_->compute(n, tmp);
                const float wifiGain = sourceGain_[kSourceWifi];
                if (wifiGain != 0.0f) {
                    float peak = wifiPeak_.load(std::memory_order_relaxed);
                    for (int i = 0; i < n; ++i) {
                        const float w = tmp[i] * wifiGain;
                        mix[i] += w;
                        // WiFi contribution to the final mix (before master gain and
                        // before the +/-0.95 safety clamp), max abs since last poll.
                        const float a = std::fabs(w * masterGain_);
                        if (a > peak) peak = a;
                    }
                    wifiPeak_.store(peak, std::memory_order_relaxed);
                }
            }

            // Continuous cell pulsar drone (exc-c). Host-side one-pole ramp of
            // f0/formants/formant gains/level and tone params (exciter, q,
            // noiseMix, pulseWidth, outLP) with tau 1.5 s so tower/config
            // changes and select/off fades glide; compute() is skipped while
            // inactive and the smoothed level is 0 (CPU).
            if (pulsarZonesOk_) {
                const bool sounding =
                    pulsarActiveTarget_ || pulsarTargetLevel_ > 1e-4f || pulsarCurLevel_ > 1e-4f;
                if (sounding) {
                    const int srNow = std::max(1, sampleRate_.load());
                    const float coef =
                        1.0f - std::exp(-(float)n / (kPulsarSmoothTau * (float)srNow));
                    pulsarCurF0_ += coef * (pulsarTargetF0_ - pulsarCurF0_);
                    pulsarCurF1_ += coef * (pulsarTargetF1_ - pulsarCurF1_);
                    pulsarCurF2_ += coef * (pulsarTargetF2_ - pulsarCurF2_);
                    pulsarCurF3_ += coef * (pulsarTargetF3_ - pulsarCurF3_);
                    pulsarCurG1_ += coef * (pulsarTargetG1_ - pulsarCurG1_);
                    pulsarCurG2_ += coef * (pulsarTargetG2_ - pulsarCurG2_);
                    pulsarCurG3_ += coef * (pulsarTargetG3_ - pulsarCurG3_);
                    pulsarCurLevel_ += coef * (pulsarTargetLevel_ - pulsarCurLevel_);
                    pulsarCurExciter_ += coef * (pulsarTargetExciter_ - pulsarCurExciter_);
                    pulsarCurQ_ += coef * (pulsarTargetQ_ - pulsarCurQ_);
                    pulsarCurNoiseMix_ += coef * (pulsarTargetNoiseMix_ - pulsarCurNoiseMix_);
                    pulsarCurPulseWidth_ += coef * (pulsarTargetPulseWidth_ - pulsarCurPulseWidth_);
                    pulsarCurOutLP_ += coef * (pulsarTargetOutLP_ - pulsarCurOutLP_);
                    if (pulsarCurLevel_ < 1e-5f && pulsarTargetLevel_ <= 0.0f) {
                        pulsarCurLevel_ = 0.0f;
                    }
                    *pulsarF0Zone_ = pulsarCurF0_;
                    *pulsarF1Zone_ = pulsarCurF1_;
                    *pulsarF2Zone_ = pulsarCurF2_;
                    *pulsarF3Zone_ = pulsarCurF3_;
                    *pulsarG1Zone_ = pulsarCurG1_;
                    *pulsarG2Zone_ = pulsarCurG2_;
                    *pulsarG3Zone_ = pulsarCurG3_;
                    *pulsarGainZone_ = pulsarCurLevel_;
                    *pulsarExciterZone_ = pulsarCurExciter_;
                    *pulsarQZone_ = pulsarCurQ_;
                    *pulsarNoiseMixZone_ = pulsarCurNoiseMix_;
                    *pulsarPulseWidthZone_ = pulsarCurPulseWidth_;
                    *pulsarOutLPZone_ = pulsarCurOutLP_;
                    if (pulsarCurLevel_ > 0.0f) {
                        pulsarDsp_->compute(n, tmp);
                        const float cellGain = sourceGain_[kSourceCell];
                        if (cellGain != 0.0f) {
                            float peak = pulsarPeak_.load(std::memory_order_relaxed);
                            for (int i = 0; i < n; ++i) {
                                const float p = tmp[i] * cellGain;
                                mix[i] += p;
                                // Pulsar contribution to the final mix (pre master
                                // + pre +/-0.95 clamp), max abs since last poll.
                                const float a = std::fabs(p * masterGain_);
                                if (a > peak) peak = a;
                            }
                            pulsarPeak_.store(peak, std::memory_order_relaxed);
                        }
                    }
                }
            }

            for (int i = 0; i < n; ++i) {
                float s = mix[i] * masterGain_;
                if (fadingOut_) {
                    if (outFade > 0.0f) {
                        outFade -= stopFadeDec_;
                        if (outFade < 0.0f) outFade = 0.0f;
                    }
                    s *= outFade;
                }
                if (s > 0.95f) s = 0.95f;
                else if (s < -0.95f) s = -0.95f;
                float* frame = out + (size_t)(done + i) * channels;
                for (int c = 0; c < channels; ++c) frame[c] = s;
            }
            done += n;
        }
        fadeGain_ = outFade;
        if (fadingOut_ && outFade <= 0.0f) {
            for (int i = 0; i < kTotalVoices; ++i) voices_[i].active = false;
            activeVoices_.store(0);
            fadeDone_.store(true);
        } else {
            int active = 0;
            for (int i = 0; i < kTotalVoices; ++i) {
                if (voices_[i].active) ++active;
            }
            activeVoices_.store(active);
        }
        return oboe::DataCallbackResult::Continue;
    }

    void onErrorAfterClose(oboe::AudioStream*, oboe::Result error) override {
        LOGI("error=streamClosed %s", oboe::convertToText(error));
    }

private:
    void allocateVoices() {
        int idx = 0;
        for (int inst = 0; inst < kNumInstruments; ++inst) {
            for (int k = 0; k < kVoicesPerInstr[inst]; ++k) {
                Voice& v = voices_[idx++];
                v.instrument = inst;
                switch (inst) {
                    case kInstrBar: v.dsp.reset(createBleBarVoice()); break;
                    case kInstrMembrane: v.dsp.reset(createMembraneVoice()); break;
                    default: v.dsp.reset(createClassicVoice()); break;
                }
                v.pFreq = v.dsp->zone("freq");
                v.pDecay = v.dsp->zone("decay");
                v.pBright = v.dsp->zone("brightness");
                v.pGain = v.dsp->zone("gain");
                v.pGate = v.dsp->zone("gate");
                v.pLp = (inst == kInstrClassic) ? v.dsp->zone("outLP") : nullptr;
                v.pMaterial = (inst == kInstrBar) ? v.dsp->zone("material") : nullptr;
                v.pRatio = (inst == kInstrClassic) ? v.dsp->zone("ratio") : nullptr;
                v.pModDecay = (inst == kInstrClassic) ? v.dsp->zone("modDecay") : nullptr;
            }
        }
        // Continuous WiFi additive instrument (32 partials; NOT in the note pools).
        wifiDsp_.reset(createWifiAdditiveVoice());
        for (int i = 0; i < kNumPartials; ++i) {
            char fbuf[16];
            char gbuf[16];
            std::snprintf(fbuf, sizeof(fbuf), "p%df", i + 1);
            std::snprintf(gbuf, sizeof(gbuf), "p%dg", i + 1);
            wifiFreqZones_[i] = wifiDsp_->zone(fbuf);
            wifiGainZones_[i] = wifiDsp_->zone(gbuf);
        }
        wifiSmoothZone_ = wifiDsp_->zone("smooth");
        wifiBrightZone_ = wifiDsp_->zone("brightness");
        wifiNormZone_ = wifiDsp_->zone("norm");
        wifiGainZone_ = wifiDsp_->zone("gain");
        wifiHeadroomZone_ = wifiDsp_->zone("headroom");
        bool zonesOk = wifiSmoothZone_ != nullptr && wifiBrightZone_ != nullptr &&
                       wifiNormZone_ != nullptr && wifiGainZone_ != nullptr &&
                       wifiHeadroomZone_ != nullptr;
        for (int i = 0; i < kNumPartials; ++i) {
            zonesOk = zonesOk && wifiFreqZones_[i] != nullptr && wifiGainZones_[i] != nullptr;
        }
        wifiZonesOk_ = zonesOk;
        if (!zonesOk) LOGI("error=wifiZonesMissing (check ZoneMap capacity / control labels)");

        // Continuous cell pulsar drone (cell_pulsar_v3; tone params settings-driven).
        pulsarDsp_.reset(createCellPulsarVoice());
        pulsarF0Zone_ = pulsarDsp_->zone("f0");
        pulsarF1Zone_ = pulsarDsp_->zone("formant1_freq");
        pulsarF2Zone_ = pulsarDsp_->zone("formant2_freq");
        pulsarF3Zone_ = pulsarDsp_->zone("formant3_freq");
        pulsarG1Zone_ = pulsarDsp_->zone("formant1_gain");
        pulsarG2Zone_ = pulsarDsp_->zone("formant2_gain");
        pulsarG3Zone_ = pulsarDsp_->zone("formant3_gain");
        pulsarGainZone_ = pulsarDsp_->zone("gain");
        pulsarQZone_ = pulsarDsp_->zone("q");
        pulsarNoiseMixZone_ = pulsarDsp_->zone("noiseMix");
        pulsarExciterZone_ = pulsarDsp_->zone("exciter");
        pulsarPulseWidthZone_ = pulsarDsp_->zone("pulseWidth");
        pulsarOutLPZone_ = pulsarDsp_->zone("outLP");
        bool pOk = pulsarF0Zone_ && pulsarF1Zone_ && pulsarF2Zone_ && pulsarF3Zone_ &&
                   pulsarG1Zone_ && pulsarG2Zone_ && pulsarG3Zone_ && pulsarGainZone_ &&
                   pulsarQZone_ && pulsarNoiseMixZone_ && pulsarExciterZone_ &&
                   pulsarPulseWidthZone_ && pulsarOutLPZone_;
        pulsarZonesOk_ = pOk;
        if (!pOk) LOGI("error=pulsarZonesMissing (check ZoneMap capacity / control labels)");
        voicesAllocated_ = true;
    }

    void processEvents() {
        Event e;
        while (ring_.pop(e)) {
            switch (e.type) {
                case EV_NOTE_ON: handleNoteOn(e); break;
                case EV_SET_MASTER_GAIN:
                    masterGain_ = std::clamp(e.value, 0.0f, 2.0f);
                    break;
                case EV_SET_SOURCE_GAIN:
                    sourceGain_[std::clamp<int>(e.source, 0, kNumSources - 1)] =
                        std::clamp(e.value, 0.0f, 2.0f);
                    break;
                case EV_SET_PARAM:
                    switch (e.paramId) {
                        case kParamBrightness: brightnessDefault_ = std::clamp(e.value, 0.0f, 1.0f); break;
                        case kParamClassicLp: classicLp_ = std::clamp(e.value, 200.0f, 5000.0f); break;
                        case kParamDecayScale: decayScaleGlobal_ = std::clamp(e.value, 0.25f, 2.0f); break;
                        case kParamTrimBar:
                        case kParamTrimMembrane:
                        case kParamTrimClassic: {
                            int ti = e.paramId - kParamTrimBar;
                            if (ti >= 0 && ti < kNumInstruments) trim_[ti] = std::clamp(e.value, 0.0f, 2.0f);
                            break;
                        }
                        case kParamBarMaterial:
                            barMaterial_ = std::clamp(e.value, 0.0f, 2.0f);
                            break;
                        case kParamWifiHeadroom:
                            if (wifiZonesOk_) *wifiHeadroomZone_ = std::clamp(e.value, 0.1f, 1.0f);
                            break;
                        case kParamWifiBrightness:
                            if (wifiZonesOk_) *wifiBrightZone_ = std::clamp(e.value, 100.0f, 20000.0f);
                            break;
                        case kParamPulsarExciter:
                            pulsarTargetExciter_ = std::clamp(e.value, 0.0f, 2.0f);
                            pulsarCfgExciter_.store(pulsarTargetExciter_, std::memory_order_relaxed);
                            break;
                        case kParamPulsarQ:
                            pulsarTargetQ_ = std::clamp(e.value, 1.0f, 40.0f);
                            pulsarCfgQ_.store(pulsarTargetQ_, std::memory_order_relaxed);
                            break;
                        case kParamPulsarNoiseMix:
                            pulsarTargetNoiseMix_ = std::clamp(e.value, 0.0f, 1.0f);
                            pulsarCfgNoiseMix_.store(pulsarTargetNoiseMix_, std::memory_order_relaxed);
                            break;
                        case kParamPulsarPulseWidth:
                            pulsarTargetPulseWidth_ = std::clamp(e.value, 0.05f, 0.60f);
                            pulsarCfgPulseWidth_.store(pulsarTargetPulseWidth_, std::memory_order_relaxed);
                            break;
                        case kParamPulsarOutLP:
                            pulsarTargetOutLP_ = std::clamp(e.value, 300.0f, 12000.0f);
                            pulsarCfgOutLP_.store(pulsarTargetOutLP_, std::memory_order_relaxed);
                            break;
                        default: break;
                    }
                    break;
                case EV_ALL_NOTES_OFF:
                    for (int i = 0; i < kTotalVoices; ++i) {
                        voices_[i].active = false;
                        *voices_[i].pGate = 0.0f;
                    }
                    activeVoices_.store(0);
                    break;
                case EV_CELL_PULSAR:
                    pulsarActiveTarget_ = (e.instrument != 0);
                    pulsarTargetF0_ = std::clamp(e.aux[0], 30.0f, 220.0f);
                    // Formant freqs: wide safe ranges so f0/73 scaling of the
                    // v3 presets stays proportional up to f0=220 (ah F3 <= 7.4 kHz).
                    pulsarTargetF1_ = std::clamp(e.aux[1], 100.0f, 3000.0f);
                    pulsarTargetF2_ = std::clamp(e.aux[2], 300.0f, 8000.0f);
                    pulsarTargetF3_ = std::clamp(e.aux[3], 800.0f, 12000.0f);
                    pulsarTargetG1_ = std::clamp(e.aux[4], 0.0f, 1.0f);
                    pulsarTargetG2_ = std::clamp(e.aux[5], 0.0f, 1.0f);
                    pulsarTargetG3_ = std::clamp(e.aux[6], 0.0f, 1.0f);
                    pulsarTargetLevel_ = std::clamp(e.aux[7], 0.0f, 1.0f);
                    break;
                default: break;
            }
        }
    }

    void handleNoteOn(const Event& e) {
        if (e.instrument >= kNumInstruments) return;
        Voice* chosen = nullptr;
        for (int i = 0; i < kTotalVoices; ++i) {
            if (voices_[i].instrument == e.instrument && !voices_[i].active) {
                chosen = &voices_[i];
                break;
            }
        }
        if (chosen == nullptr) {
            // Pool exhausted: steal the oldest active voice in this instrument.
            for (int i = 0; i < kTotalVoices; ++i) {
                if (voices_[i].instrument != e.instrument) continue;
                if (chosen == nullptr || voices_[i].seq < chosen->seq) chosen = &voices_[i];
            }
            stolen_.fetch_add(1);
        }
        if (chosen == nullptr) return;

        const int sr = std::max(1, sampleRate_.load());
        const float decay = std::clamp(kBaseDecay[e.instrument] * e.decayScale * decayScaleGlobal_,
                                       0.05f, 8.0f);
        // Estimated audible lifetime: T60 * 2.4 (about -144 dB) + a short guard.
        // Every pool's DSP amplitude T60 equals `decay` (classic FM ampEnv T60 =
        // decay; the old ping's 1.6 decayMul is gone).
        const float lifeSec = std::clamp(decay * 2.4f + 0.2f, 0.6f, 8.0f);

        Voice& v = *chosen;
        v.source = std::clamp<int>(e.source, 0, kNumSources - 1);
        v.velocity = std::clamp(e.velocity, 0.0f, 1.0f);
        v.seq = ++seq_;
        v.env = 0.0f;
        v.attackInc = attackInc_;
        v.remainingFrames = (int)(lifeSec * (float)sr);
        v.active = true;
        v.needGateReset = true;

        *v.pFreq = std::clamp(e.freq, 20.0f, 4000.0f);
        *v.pDecay = decay;
        *v.pBright = std::clamp(e.brightness, 0.0f, 1.0f);
        *v.pGain = kBaseGain[e.instrument];
        if (v.pLp != nullptr) *v.pLp = classicLp_;
        if (v.pRatio != nullptr) *v.pRatio = kClassicFmRatio;
        if (v.pModDecay != nullptr) *v.pModDecay = kClassicFmModDecay;
        if (v.pMaterial != nullptr) {
            // BLE material applies to BLE (source 0) only; neutral/bar-chirp
            // keeps marimba (0).
            *v.pMaterial = (e.source == 0)
                ? std::clamp(std::round(barMaterial_), 0.0f, 2.0f) : 0.0f;
        }
        *v.pGate = 1.0f;  // rising edge fires the strike on the next compute block

        notesPlayed_.fetch_add(1);
        if (e.instrument == kInstrBar) notesBar_.fetch_add(1);
        else if (e.instrument == kInstrMembrane) notesMembrane_.fetch_add(1);
        else notesClassic_.fetch_add(1);
    }

    std::mutex apiMutex_;
    std::shared_ptr<oboe::AudioStream> stream_;
    bool voicesAllocated_ = false;
    Voice voices_[kTotalVoices];
    std::unique_ptr<FaustVoice> wifiDsp_;
    bool wifiZonesOk_ = false;
    FAUSTFLOAT* wifiFreqZones_[kNumPartials] = {};
    FAUSTFLOAT* wifiGainZones_[kNumPartials] = {};
    FAUSTFLOAT* wifiSmoothZone_ = nullptr;
    FAUSTFLOAT* wifiBrightZone_ = nullptr;
    FAUSTFLOAT* wifiNormZone_ = nullptr;
    FAUSTFLOAT* wifiGainZone_ = nullptr;
    FAUSTFLOAT* wifiHeadroomZone_ = nullptr;

    // Continuous cell pulsar (cell_pulsar_v3) DSP + cached zones + audio-thread
    // smoothing state. Targets/current values are only touched in callback
    // (targets via processEvents ring), reset in start()/stop() while stopped.
    std::unique_ptr<FaustVoice> pulsarDsp_;
    bool pulsarZonesOk_ = false;
    FAUSTFLOAT* pulsarF0Zone_ = nullptr;
    FAUSTFLOAT* pulsarF1Zone_ = nullptr;
    FAUSTFLOAT* pulsarF2Zone_ = nullptr;
    FAUSTFLOAT* pulsarF3Zone_ = nullptr;
    FAUSTFLOAT* pulsarG1Zone_ = nullptr;
    FAUSTFLOAT* pulsarG2Zone_ = nullptr;
    FAUSTFLOAT* pulsarG3Zone_ = nullptr;
    FAUSTFLOAT* pulsarGainZone_ = nullptr;
    FAUSTFLOAT* pulsarQZone_ = nullptr;
    FAUSTFLOAT* pulsarNoiseMixZone_ = nullptr;
    FAUSTFLOAT* pulsarExciterZone_ = nullptr;
    FAUSTFLOAT* pulsarPulseWidthZone_ = nullptr;
    FAUSTFLOAT* pulsarOutLPZone_ = nullptr;
    bool pulsarActiveTarget_ = false;
    float pulsarTargetF0_ = 65.0f, pulsarCurF0_ = 65.0f;
    float pulsarTargetF1_ = 650.0f, pulsarCurF1_ = 650.0f;
    float pulsarTargetF2_ = 970.5f, pulsarCurF2_ = 970.5f;
    float pulsarTargetF3_ = 2172.6f, pulsarCurF3_ = 2172.6f;
    float pulsarTargetG1_ = 1.0f, pulsarCurG1_ = 1.0f;
    float pulsarTargetG2_ = 0.55f, pulsarCurG2_ = 0.55f;
    float pulsarTargetG3_ = 0.25f, pulsarCurG3_ = 0.25f;
    float pulsarTargetLevel_ = 0.0f, pulsarCurLevel_ = 0.0f;
    // Pulsar tone params (settings-driven, same kPulsarSmoothTau glide).
    float pulsarTargetExciter_ = 2.0f, pulsarCurExciter_ = 2.0f;
    float pulsarTargetQ_ = 5.0f, pulsarCurQ_ = 5.0f;
    float pulsarTargetNoiseMix_ = 0.0f, pulsarCurNoiseMix_ = 0.0f;
    float pulsarTargetPulseWidth_ = 0.40f, pulsarCurPulseWidth_ = 0.40f;
    float pulsarTargetOutLP_ = 1200.0f, pulsarCurOutLP_ = 1200.0f;
    SpscRing ring_;

    // Audio-thread state (reads/writes only in callback, reset in start() while stopped).
    float masterGain_ = 0.8f;
    float sourceGain_[kNumSources] = {1.0f, 1.0f, 1.0f, 1.0f, 1.0f};
    float brightnessDefault_ = 0.6f;
    float classicLp_ = 1200.0f;
    float decayScaleGlobal_ = 1.0f;
    float barMaterial_ = 0.0f;
    float trim_[kNumInstruments] = {1.0f, 1.0f, 1.0f};
    uint64_t seq_ = 0;
    float attackInc_ = 1.0f / 220.5f;
    float stopFadeDec_ = 1.0f / 3528.0f;
    float fadeGain_ = 1.0f;
    bool fadingOut_ = false;

    std::atomic<bool> running_{false};
    std::atomic<bool> stopRequested_{false};
    std::atomic<bool> fadeDone_{false};
    std::atomic<int> sampleRate_{0};
    std::atomic<int> activeVoices_{0};
    std::atomic<int64_t> notesPlayed_{0};
    std::atomic<int64_t> notesBar_{0};
    std::atomic<int64_t> notesMembrane_{0};
    std::atomic<int64_t> notesClassic_{0};
    std::atomic<int64_t> stolen_{0};
    std::atomic<int64_t> ringDropped_{0};
    std::atomic<float> wifiPeak_{0.0f};  // max |wifi*G_wifi*masterGain| since stats poll
    std::atomic<float> pulsarPeak_{0.0f}; // max |pulsar*G_cell*masterGain| since stats poll
    std::atomic<float> membranePeak_{0.0f}; // max |membrane voice*masterGain| since stats poll
    // Native readback of the last applied pulsar tone targets (written in
    // EV_SET_PARAM on the audio thread, read by JNI getStats).
    std::atomic<float> pulsarCfgExciter_{2.0f};
    std::atomic<float> pulsarCfgQ_{5.0f};
    std::atomic<float> pulsarCfgNoiseMix_{0.0f};
    std::atomic<float> pulsarCfgPulseWidth_{0.40f};
    std::atomic<float> pulsarCfgOutLP_{1200.0f};
};

FaustEngine& engine() {
    static FaustEngine e;
    return e;
}

}  // namespace

extern "C" {

JNIEXPORT jboolean JNICALL
Java_io_github_kerianvaraine_son_1net_faust_FaustNative_nativeInit(JNIEnv*, jobject) {
    return engine().init() ? JNI_TRUE : JNI_FALSE;
}

JNIEXPORT jboolean JNICALL
Java_io_github_kerianvaraine_son_1net_faust_FaustNative_nativeStart(JNIEnv*, jobject) {
    return engine().start() ? JNI_TRUE : JNI_FALSE;
}

JNIEXPORT void JNICALL
Java_io_github_kerianvaraine_son_1net_faust_FaustNative_nativeStop(JNIEnv*, jobject) {
    engine().stop();
}

JNIEXPORT jboolean JNICALL
Java_io_github_kerianvaraine_son_1net_faust_FaustNative_nativeNoteOn(
    JNIEnv*, jobject, jint instrument, jint source, jfloat freq, jfloat velocity,
    jfloat decayScale, jfloat brightness) {
    return engine().noteOn(instrument, source, freq, velocity, decayScale, brightness)
        ? JNI_TRUE : JNI_FALSE;
}

JNIEXPORT jboolean JNICALL
Java_io_github_kerianvaraine_son_1net_faust_FaustNative_nativeSetMasterGain(JNIEnv*, jobject, jfloat gain) {
    return engine().setMasterGain(gain) ? JNI_TRUE : JNI_FALSE;
}

JNIEXPORT jboolean JNICALL
Java_io_github_kerianvaraine_son_1net_faust_FaustNative_nativeSetSourceGain(
    JNIEnv*, jobject, jint source, jfloat gain) {
    return engine().setSourceGain(source, gain) ? JNI_TRUE : JNI_FALSE;
}

JNIEXPORT jboolean JNICALL
Java_io_github_kerianvaraine_son_1net_faust_FaustNative_nativeSetParam(
    JNIEnv*, jobject, jint paramId, jfloat value) {
    return engine().setParam(paramId, value) ? JNI_TRUE : JNI_FALSE;
}

JNIEXPORT jlongArray JNICALL
Java_io_github_kerianvaraine_son_1net_faust_FaustNative_nativeGetStats(JNIEnv* env, jobject) {
    jlong vals[17];
    engine().getStats(vals);
    jlongArray arr = env->NewLongArray(17);
    if (arr != nullptr) {
        env->SetLongArrayRegion(arr, 0, 17, vals);
    }
    return arr;
}

JNIEXPORT jboolean JNICALL
Java_io_github_kerianvaraine_son_1net_faust_FaustNative_nativeUpdateWifiPartials(
    JNIEnv* env, jobject, jfloatArray freqs, jfloatArray gains, jfloat smooth) {
    if (freqs == nullptr || gains == nullptr) return JNI_FALSE;
    if (env->GetArrayLength(freqs) < 32 || env->GetArrayLength(gains) < 32) return JNI_FALSE;
    float f[32];
    float g[32];
    env->GetFloatArrayRegion(freqs, 0, 32, f);
    env->GetFloatArrayRegion(gains, 0, 32, g);
    return engine().updateWifiPartials(f, g, smooth) ? JNI_TRUE : JNI_FALSE;
}

JNIEXPORT jfloatArray JNICALL
Java_io_github_kerianvaraine_son_1net_faust_FaustNative_nativeGetWifiPartials(JNIEnv* env, jobject) {
    float vals[67];
    engine().getWifiPartials(vals);
    jfloatArray arr = env->NewFloatArray(67);
    if (arr != nullptr) {
        env->SetFloatArrayRegion(arr, 0, 67, vals);
    }
    return arr;
}

JNIEXPORT jboolean JNICALL
Java_io_github_kerianvaraine_son_1net_faust_FaustNative_nativeSetCellPulsar(
    JNIEnv*, jobject, jboolean active, jfloat f0, jfloat f1, jfloat f2, jfloat f3,
    jfloat g1, jfloat g2, jfloat g3, jfloat level) {
    return engine().setCellPulsar(active == JNI_TRUE, f0, f1, f2, f3, g1, g2, g3, level)
        ? JNI_TRUE : JNI_FALSE;
}

}  // extern "C"
