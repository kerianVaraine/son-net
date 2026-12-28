// son-net Faust BLE v2 refinement lab harness (ADDITIVE: harness.cpp and all its modes are untouched).
//
// Build from faust/ (one generated DSP per executable, same convention as harness.cpp):
//   g++ -O2 -std=c++17 -DGEN_BAR2      harness_ble.cpp -o out/harness_ble_bar2.exe
//   g++ -O2 -std=c++17 -DGEN_PITCHDROP harness_ble.cpp -o out/harness_ble_pitchdrop.exe
//   g++ -O2 -std=c++17 -DGEN_FM        harness_ble.cpp -o out/harness_ble_fm.exe
// Run (from faust/):
//   out/harness_ble_bar2.exe out ; out/harness_ble_pitchdrop.exe out ; out/harness_ble_fm.exe out
//
// What it renders (all 44.1 kHz 16-bit mono WAV, 16-bit, same stats line as harness.cpp):
//  - BLE strike SEQUENCES (~13.17 s): 90 bpm grid (beat = 29400 samples exactly), 4 bars of 4 beats
//    rooted at 220 / 330 / 440 / 660 Hz, pitches on a minor-pentatonic ratio set (1, 6/5, 4/3, 3/2,
//    9/5, 2), 22 strikes with syncopation, per-strike velocity from a simulated RSSI/rate table via
//    the mapper's BLE formula (lib/core/mapper.dart: strength=(rssi+95)/60, activity=rate/4,
//    v=(0.06+0.89*strength^1.5)*(0.8+0.2*activity)). App voicing mirrored: DSP gain = 0.8
//    (kBaseGain), velocity applied as a 5 ms linear ramp envelope per strike (kAttackSeconds), each
//    strike rendered on a fresh Engine with a per-strike pre-roll offset so the noise-burst exciter
//    excites a different noise slice every strike (realisation spread, like the app's voice pool).
//    The summed mix is edge-faded and peak-normalised to 0.85 (raw peak printed on the "seq" line).
//  - Single-strike probes (2.50 s, pre-roll 0.05 s = frame 2205, 20 ms gate pulse at 2205/3087,
//    gain 0.8): aligned with faust-mcp `--sr 44100 --param gate=0 --at 2205 gate=1 --at 3087 gate=0`.

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif

struct Meta {
    virtual ~Meta() {}
    virtual void declare(const char*, const char*) {}
};

struct UI {
    virtual ~UI() {}
    virtual void openTab(const char*) {}
    virtual void openHorizontalBox(const char*) {}
    virtual void openVerticalBox(const char*) {}
    virtual void closeBox() {}
    virtual void addButton(const char*, FAUSTFLOAT*) {}
    virtual void addCheckButton(const char*, FAUSTFLOAT*) {}
    virtual void addVerticalSlider(const char*, FAUSTFLOAT*, FAUSTFLOAT, FAUSTFLOAT, FAUSTFLOAT, FAUSTFLOAT) {}
    virtual void addHorizontalSlider(const char*, FAUSTFLOAT*, FAUSTFLOAT, FAUSTFLOAT, FAUSTFLOAT, FAUSTFLOAT) {}
    virtual void addNumEntry(const char*, FAUSTFLOAT*, FAUSTFLOAT, FAUSTFLOAT, FAUSTFLOAT, FAUSTFLOAT) {}
    virtual void addHorizontalBargraph(const char*, FAUSTFLOAT*, FAUSTFLOAT, FAUSTFLOAT) {}
    virtual void addVerticalBargraph(const char*, FAUSTFLOAT*, FAUSTFLOAT, FAUSTFLOAT) {}
    virtual void declare(FAUSTFLOAT*, const char*, const char*) {}
};

struct dsp {
    virtual ~dsp() {}
};

#if defined(GEN_BAR2)
#include "gen/ble_bar2.cpp"
#define BLE_MODE 0
#elif defined(GEN_PITCHDROP)
#include "gen/ble2_pitchdrop.cpp"
#define BLE_MODE 1
#elif defined(GEN_FM)
#include "gen/ble2_fm.cpp"
#define BLE_MODE 2
#else
#error "compile with -DGEN_BAR2, -DGEN_PITCHDROP or -DGEN_FM"
#endif

// ---------------- UI shim: remembers every slider zone by its label (same as harness.cpp) ----------------
struct ZoneMap : public UI {
    std::map<std::string, FAUSTFLOAT*> zones;
    void addButton(const char* l, FAUSTFLOAT* z) override { zones[l] = z; }
    void addCheckButton(const char* l, FAUSTFLOAT* z) override { zones[l] = z; }
    void addVerticalSlider(const char* l, FAUSTFLOAT* z, FAUSTFLOAT, FAUSTFLOAT, FAUSTFLOAT, FAUSTFLOAT) override { zones[l] = z; }
    void addHorizontalSlider(const char* l, FAUSTFLOAT* z, FAUSTFLOAT, FAUSTFLOAT, FAUSTFLOAT, FAUSTFLOAT) override { zones[l] = z; }
    void addNumEntry(const char* l, FAUSTFLOAT* z, FAUSTFLOAT, FAUSTFLOAT, FAUSTFLOAT, FAUSTFLOAT) override { zones[l] = z; }
};

static const int SR = 44100;

struct Engine {
    mydsp d;
    ZoneMap ui;
    explicit Engine() {
        d.init(SR);
        d.buildUserInterface(&ui);
        d.instanceClear();
    }
    void set(const std::string& name, float v) {
        auto it = ui.zones.find(name);
        if (it == ui.zones.end()) {
            std::fprintf(stderr, "harness_ble: control '%s' not found in generated DSP\n", name.c_str());
            std::exit(2);
        }
        *it->second = (FAUSTFLOAT)v;
    }
    void render(std::vector<float>& out, int nframes) {
        const int BLOCK = 256;
        float buf[BLOCK];
        FAUSTFLOAT* outputs[1] = { buf };
        while (nframes > 0) {
            int n = std::min(BLOCK, nframes);
            d.compute(n, nullptr, outputs);
            out.insert(out.end(), buf, buf + n);
            nframes -= n;
        }
    }
};

// ---------------- minimal 16-bit PCM mono WAV writer (same as harness.cpp) ----------------
static void put16(std::vector<uint8_t>& b, uint16_t v) { b.push_back(v & 0xFF); b.push_back((v >> 8) & 0xFF); }
static void put32(std::vector<uint8_t>& b, uint32_t v) { for (int i = 0; i < 4; ++i) b.push_back((v >> (8 * i)) & 0xFF); }
static void putTag(std::vector<uint8_t>& b, const char* t) { for (int i = 0; i < 4; ++i) b.push_back((uint8_t)t[i]); }

static bool writeWav(const std::string& path, const std::vector<float>& x) {
    std::vector<uint8_t> pcm;
    pcm.reserve(x.size() * 2);
    for (float s : x) {
        float c = std::max(-1.0f, std::min(1.0f, s));
        int16_t v = (int16_t)std::lrintf(c * 32767.0f);
        put16(pcm, (uint16_t)v);
    }
    std::vector<uint8_t> h;
    putTag(h, "RIFF"); put32(h, (uint32_t)(36 + pcm.size())); putTag(h, "WAVE");
    putTag(h, "fmt "); put32(h, 16); put16(h, 1); put16(h, 1);
    put32(h, (uint32_t)SR); put32(h, (uint32_t)(SR * 2)); put16(h, 2); put16(h, 16);
    putTag(h, "data"); put32(h, (uint32_t)pcm.size());
    FILE* f = std::fopen(path.c_str(), "wb");
    if (!f) { std::perror(path.c_str()); return false; }
    std::fwrite(h.data(), 1, h.size(), f);
    std::fwrite(pcm.data(), 1, pcm.size(), f);
    std::fclose(f);
    return true;
}

// ---------------- stats + save (same line format as harness.cpp) ----------------
static bool saveAndReport(const std::string& path, const std::vector<float>& x) {
    double peak = 0, sum2 = 0, dc = 0;
    long nonfinite = 0, over = 0;
    for (float s : x) {
        if (!std::isfinite(s)) { ++nonfinite; continue; }
        double a = std::fabs((double)s);
        if (a > peak) peak = a;
        if (a > 1.0) ++over;
        sum2 += (double)s * s;
        dc += s;
    }
    size_t tailN = std::min<size_t>(x.size(), SR / 2);
    double tail2 = 0;
    for (size_t i = x.size() - tailN; i < x.size(); ++i) {
        if (std::isfinite(x[i])) tail2 += (double)x[i] * x[i];
    }
    double rms = std::sqrt(sum2 / std::max<size_t>(1, x.size()));
    double tailRms = std::sqrt(tail2 / std::max<size_t>(1, tailN));
    auto db = [](double v) { return v > 0 ? 20.0 * std::log10(v) : -999.0; };
    bool ok = writeWav(path, x);
    std::printf("%-36s dur=%5.2fs peak=%6.4f (%6.2f dBFS) rms=%6.4f (%6.2f dBFS) tail0.5s=%7.2f dBFS dc=%+.5f nonfinite=%ld over1.0=%ld\n",
                path.c_str(), (double)x.size() / SR, peak, db(peak), rms, db(rms), db(tailRms),
                dc / (double)std::max<size_t>(1, x.size()), nonfinite, over);
    return ok && nonfinite == 0;
}

static void fadeEdges(std::vector<float>& x, int n) {
    int N = (int)x.size();
    for (int i = 0; i < n && i < N; ++i) {
        float g = 0.5f * (1.0f - std::cos(3.14159265f * i / n));
        x[i] *= g;
        x[N - 1 - i] *= g;
    }
}

// =====================================================================================
// Sequence definition (shared by all three BLE modes so renders are A/B comparable).
// 90 bpm: beat = 60/90 s = 29400 samples at 44.1 kHz exactly. 16 beats + 2.5 s tail.
static const double BEAT_SAMPLES = 29400.0;
static const int BEATS_PER_BAR = 4;
static const int SEQ_BEATS = 16;
static const int TAIL_SAMPLES = (int)(2.5 * SR);
static const int SEQ_LEN = SEQ_BEATS * 29400 + TAIL_SAMPLES;   // 580650 frames = 13.17 s
static const float SEQ_PEAK = 0.85f;
static const float BAR_GAIN = 0.8f;      // native kBaseGain for the bar voice
static const int ATTACK_N = (int)(0.005f * SR);   // 5 ms linear velocity ramp (native kAttackSeconds)

struct Strike {
    int bar;         // 0..3 -> root 220 / 330 / 440 / 660 Hz
    double beatInBar;
    int degree;      // pentatonic ratio index (see PENTA)
    float rssi;      // simulated device RSSI EMA (dBm), -35..-95 range of the mapper
    float rate;      // simulated device advertisement rate EMA (ads/s)
};

static const float BASES[4] = {220.0f, 330.0f, 440.0f, 660.0f};
// A-minor-pentatonic steps (A C D E G A) relative to the bar root.
static const float PENTA[6] = {1.0f, 6.0f / 5.0f, 4.0f / 3.0f, 3.0f / 2.0f, 9.0f / 5.0f, 2.0f};

// 22 strikes: 5 + 6 + 5 + 6 across the four bars (some off-beat 8ths for a less mechanical grid).
static const Strike STRIKES[22] = {
    {0, 0.0, 0, -42.0f, 6.0f}, {0, 1.0, 2, -63.0f, 3.0f}, {0, 1.5, 4, -55.0f, 8.0f}, {0, 2.5, 1, -76.0f, 2.5f}, {0, 3.0, 3, -48.0f, 5.0f},
    {1, 0.0, 1, -70.0f, 3.5f}, {1, 0.5, 3, -52.0f, 7.0f}, {1, 1.5, 0, -60.0f, 4.0f}, {1, 2.0, 2, -82.0f, 1.5f}, {1, 3.0, 4, -58.0f, 5.5f}, {1, 3.5, 3, -46.0f, 8.0f},
    {2, 0.0, 0, -67.0f, 3.0f}, {2, 1.0, 4, -74.0f, 2.0f}, {2, 2.0, 2, -50.0f, 6.0f}, {2, 2.5, 5, -61.0f, 4.5f}, {2, 3.0, 3, -79.0f, 2.0f},
    {3, 0.0, 2, -44.0f, 7.0f}, {3, 0.5, 1, -65.0f, 3.5f}, {3, 1.0, 3, -56.0f, 6.0f}, {3, 1.5, 4, -71.0f, 2.5f}, {3, 2.5, 0, -53.0f, 5.0f}, {3, 3.0, 2, -59.0f, 4.0f},
};
static const int NSTRIKES = (int)(sizeof(STRIKES) / sizeof(STRIKES[0]));

// Mapper BLE velocity formula (lib/core/mapper.dart): bleVelocityMin 0.06, bleVelocityMax 0.95,
// bleVelocityCurve 1.5, bleActivityFloor 0.8, rssi range -95..-35 dBm, activity = rate/4 clamped.
static float rssiToVelocity(float rssi, float rate) {
    double strength = std::max(0.0, std::min(1.0, ((double)rssi + 95.0) / 60.0));
    double activity = std::max(0.0, std::min(1.0, (double)rate / 4.0));
    double activityFactor = 0.8 + 0.2 * activity;
    double v = (0.06 + 0.89 * std::pow(strength, 1.5)) * activityFactor;
    return (float)std::max(0.03, std::min(1.0, v));
}

#if BLE_MODE == 0
// bar2: variant = material (0 marimba, 1 vibraphone, 2 metal); defaults decay 0.9, brightness 0.6, gain 0.8.
static void applyStrike(Engine& e, float freq, int variant) {
    e.set("freq", freq);
    e.set("decay", 0.9f);
    e.set("brightness", 0.6f);
    e.set("gain", BAR_GAIN);
    e.set("material", (float)variant);
}
#elif BLE_MODE == 1
// pitchdrop: variant = pitchDrop in semitones (0 = control, identical to bar2 marimba); marimba material.
static void applyStrike(Engine& e, float freq, int variant) {
    e.set("freq", freq);
    e.set("decay", 0.9f);
    e.set("brightness", 0.6f);
    e.set("gain", BAR_GAIN);
    e.set("material", 0.0f);
    e.set("pitchDrop", (float)variant);
}
#elif BLE_MODE == 2
// fm: variant = brightness percent (20 low index / 90 high index / 60 default); ratio 3.5, modDecay 0.35.
static void applyStrike(Engine& e, float freq, int variant) {
    e.set("freq", freq);
    e.set("decay", 0.9f);
    e.set("brightness", (float)variant / 100.0f);
    e.set("ratio", 3.5f);
    e.set("modDecay", 0.35f);
    e.set("gain", BAR_GAIN);
}
#endif

// Render one strike sequence (variant passed to applyStrike).
static std::vector<float> renderSequence(int variant, const char* label) {
    std::vector<float> mix((size_t)SEQ_LEN, 0.0f);
    double vmin = 1e9, vmax = 0.0;
    for (int si = 0; si < NSTRIKES; ++si) {
        const Strike& s = STRIKES[si];
        double beat = s.bar * BEATS_PER_BAR + s.beatInBar;
        int trigIdx = (int)std::llround(beat * BEAT_SAMPLES);
        float freq = BASES[s.bar] * PENTA[s.degree];
        float vel = rssiToVelocity(s.rssi, s.rate);
        vmin = std::min(vmin, (double)vel);
        vmax = std::max(vmax, (double)vel);
        Engine e;
        applyStrike(e, freq, variant);
        e.set("gate", 0.0f);
        std::vector<float> scratch;
        int pre = 2205 + (si * 977) % 4500;   // per-strike pre-roll offset -> different noise slice
        e.render(scratch, pre);
        int need = SEQ_LEN - trigIdx;
        int pulse = std::min(need, 882);      // 20 ms gate pulse (rising edge fires the strike)
        std::vector<float> strike;
        e.set("gate", 1.0f);
        e.render(strike, pulse);
        if (need > pulse) {
            e.set("gate", 0.0f);
            e.render(strike, need - pulse);
        }
        for (int i = 0; i < need; ++i) {
            float vg = (i < ATTACK_N) ? vel * (float)i / (float)ATTACK_N : vel;
            mix[(size_t)trigIdx + i] += strike[i] * vg;
        }
    }
    fadeEdges(mix, ATTACK_N);   // 5 ms edges (first strike is at sample 0; last tail decays)
    double rawPeak = 0.0;
    for (float x : mix) rawPeak = std::max(rawPeak, (double)std::fabs((double)x));
    float scale = rawPeak > 1e-9 ? (float)(SEQ_PEAK / rawPeak) : 1.0f;
    for (float& x : mix) x *= scale;
    std::printf("seq %-26s strikes=%d bpm=90 bases=220,330,440,660 tail=2.50s vel=[%.3f..%.3f] rawPeak=%.4f norm=%.4f\n",
                label, NSTRIKES, vmin, vmax, rawPeak, scale);
    return mix;
}

// Single-strike probe: 2.50 s, trigger at frame 2205 (0.05 s pre-roll), 20 ms gate pulse.
static std::vector<float> singleProbe(float freq, int variant) {
    Engine e;
    applyStrike(e, freq, variant);
    e.set("gate", 0.0f);
    std::vector<float> out;
    e.render(out, 2205);
    e.set("gate", 1.0f);
    e.render(out, 882);
    e.set("gate", 0.0f);
    e.render(out, 110250 - (int)out.size());
    return out;
}

// =====================================================================================
#if BLE_MODE == 0
int main(int argc, char** argv) {
    std::string dir = argc > 1 ? argv[1] : "out";
    bool allOk = true;
    const char* names[3] = {"ble2_seq_bar2_marimba.wav", "ble2_seq_bar2_vibraphone.wav", "ble2_seq_bar2_metal.wav"};
    for (int m = 0; m < 3; ++m) {
        auto x = renderSequence(m, names[m]);
        allOk &= saveAndReport(dir + "/" + names[m], x);
    }
    std::printf("ble bar2 sequences %s\n", allOk ? "OK" : "FAILED");
    return allOk ? 0 : 1;
}
#elif BLE_MODE == 1
int main(int argc, char** argv) {
    std::string dir = argc > 1 ? argv[1] : "out";
    bool allOk = true;
    const char* seqNames[2] = {"ble2_seq_pitchdrop_0st.wav", "ble2_seq_pitchdrop_7st.wav"};
    const int seqPd[2] = {0, 7};
    for (int i = 0; i < 2; ++i) {
        auto x = renderSequence(seqPd[i], seqNames[i]);
        allOk &= saveAndReport(dir + "/" + seqNames[i], x);
    }
    const int pds[4] = {0, 4, 7, 12};
    for (int pd : pds) {
        auto x = singleProbe(330.0f, pd);
        allOk &= saveAndReport(dir + "/ble2_pitchdrop_330_pd" + std::to_string(pd) + ".wav", x);
    }
    std::printf("ble pitchdrop renders %s\n", allOk ? "OK" : "FAILED");
    return allOk ? 0 : 1;
}
#elif BLE_MODE == 2
int main(int argc, char** argv) {
    std::string dir = argc > 1 ? argv[1] : "out";
    bool allOk = true;
    const char* seqNames[2] = {"ble2_seq_fm_index_low.wav", "ble2_seq_fm_index_high.wav"};
    const int seqBri[2] = {20, 90};
    for (int i = 0; i < 2; ++i) {
        auto x = renderSequence(seqBri[i], seqNames[i]);
        allOk &= saveAndReport(dir + "/" + seqNames[i], x);
    }
    const float freqs[3] = {220.0f, 330.0f, 440.0f};
    for (float f : freqs) {
        auto x = singleProbe(f, 60);
        allOk &= saveAndReport(dir + "/ble2_fm_" + std::to_string((int)f) + ".wav", x);
    }
    allOk &= saveAndReport(dir + "/ble2_fm_330_idx_low.wav", singleProbe(330.0f, 20));
    allOk &= saveAndReport(dir + "/ble2_fm_330_idx_high.wav", singleProbe(330.0f, 90));
    std::printf("ble fm renders %s\n", allOk ? "OK" : "FAILED");
    return allOk ? 0 : 1;
}
#endif
