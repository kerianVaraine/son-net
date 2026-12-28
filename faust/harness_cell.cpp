// son-net - desktop render harness for the cell2 refinement lab (additive; does not touch harness.cpp).
// Build (from faust/):
//   g++ -O2 -std=c++17 -DGEN_CELL2_PULSAR          harness_cell.cpp -o out/harness_cell2_pulsar.exe
//   g++ -O2 -std=c++17 -DGEN_CELL2_MEMBRANE_SEQ    harness_cell.cpp -o out/harness_cell2_membrane_seq.exe
//   g++ -O2 -std=c++17 -DGEN_CELL2_STATIC_PULSAR   harness_cell.cpp -o out/harness_cell2_static_pulsar.exe
//   g++ -O2 -std=c++17 -DGEN_CELL2_STATIC_MEMBRANE harness_cell.cpp -o out/harness_cell2_static_membrane.exe
// Run (from faust/):
//   out/harness_cell2_pulsar.exe out ; out/harness_cell2_membrane_seq.exe out
//   out/harness_cell2_static_pulsar.exe out ; out/harness_cell2_static_membrane.exe out
//
// NEW CELL STAGING (documented in faust/NOTES-cell.md):
//   raw       = clamp((rssi + 120) / 60, 0, 1)            (linear strength; rssi -105 -> 0.25, -84 -> 0.6)
//   strength01= raw ^ 0.6
//   LEVEL     = clamp(strength01 * 1.3, 0, 1)             (trim 1.3)
//   pulsar   : `gain` zone = LEVEL
//   membrane : voice velocity = LEVEL, trim.membrane = 1.3, DSP internal gain = 0.8
//              -> effective output scale = 0.8 * LEVEL * 1.3 = 1.04 * LEVEL
//                 (desktop renders set the membrane DSP `gain` zone to this effective value;
//                  the membrane DSP is linear in `gain`. Static matched-peak ref uses
//                  velocity 1.0 * trim 1.3 = 1.3 -> effective gain 0.8 * 1.3 = 1.04.)
//   raw 0.25 -> strength01 0.435275 -> LEVEL 0.565858 -> pulsar gain 0.565858; membrane eff. gain 0.588492
//   raw 0.60 -> strength01 0.736022 -> LEVEL 0.956828 -> pulsar gain 0.956828; membrane eff. gain 0.995102

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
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

#if defined(GEN_CELL2_PULSAR)
#include "gen/cell2_pulsar.cpp"
#elif defined(GEN_CELL2_MEMBRANE_SEQ)
#include "gen/cell2_membrane_seq.cpp"
#elif defined(GEN_CELL2_STATIC_PULSAR)
#include "gen/cell_pulsar_v3.cpp"
#elif defined(GEN_CELL2_STATIC_MEMBRANE)
#include "gen/cell_membrane.cpp"
#else
#error "compile with -DGEN_CELL2_PULSAR, -DGEN_CELL2_MEMBRANE_SEQ, -DGEN_CELL2_STATIC_PULSAR or -DGEN_CELL2_STATIC_MEMBRANE"
#endif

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
            std::fprintf(stderr, "harness_cell: control '%s' not found in generated DSP\n", name.c_str());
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
    std::printf("%-40s dur=%5.2fs peak=%6.4f (%6.2f dBFS) rms=%6.4f (%6.2f dBFS) tail0.5s=%7.2f dBFS dc=%+.5f nonfinite=%ld over1.0=%ld\n",
                path.c_str(), (double)x.size() / SR, peak, db(peak), rms, db(rms), db(tailRms),
                dc / (double)std::max<size_t>(1, x.size()), nonfinite, over);
    return ok && nonfinite == 0;
}

// 1 s windowed RMS in dBFS on stdout (documents ramps/strikes in the sequence renders).
static void printWindowRms(const char* label, const std::vector<float>& x, double winSec) {
    const size_t W = (size_t)(winSec * SR);
    std::printf("%s windowRmsDb (%.2f s windows):", label, winSec);
    char buf[32];
    for (size_t w = 0; w + W <= x.size(); w += W) {
        double s2 = 0;
        for (size_t i = 0; i < W; ++i) s2 += (double)x[w + i] * x[w + i];
        double rms = std::sqrt(s2 / (double)W);
        double db = rms > 0 ? 20.0 * std::log10(rms) : -999.0;
        std::snprintf(buf, sizeof buf, " %.1f", db);
        std::printf("%s", buf);
    }
    std::printf("\n");
}

// ---- shared staging helpers ----
static float strength01Of(float raw) { return std::pow(std::max(0.0f, std::min(1.0f, raw)), 0.6f); }
static float levelOf(float raw) { return std::max(0.0f, std::min(1.0f, strength01Of(raw) * 1.3f)); }
static float membraneEffGain(float raw) { return 0.8f * levelOf(raw) * 1.3f; }  // 0.8 (DSP base) * velocity(LEVEL) * trim(1.3)

// Scenario towers (AppState._cellPulsarPreset):
//   LTE (RAT 13) = ah, base f0 65, formants 730/1090/2440 scaled by f0/73, gains 1/0.55/0.25, raw strength 0.25
//   NR  (RAT 20) = ee, base f0 73, formants 270/2290/3010 scaled by f0/73 (=1), gains 1/0.50/0.35, raw strength 0.60
static const float LTE_F0 = 65.0f;
static const float LTE_F1 = 730.0f * 65.0f / 73.0f;   // 650.000
static const float LTE_F2 = 1090.0f * 65.0f / 73.0f;  // 970.548
static const float LTE_F3 = 2440.0f * 65.0f / 73.0f;  // 2172.603
static const float NR_F0 = 73.0f;
static const float NR_F1 = 270.0f * 73.0f / 73.0f;    // 270
static const float NR_F2 = 2290.0f * 73.0f / 73.0f;   // 2290
static const float NR_F3 = 3010.0f * 73.0f / 73.0f;   // 3010
static const float RAW_A = 0.25f;  // rssi -105 dBm
static const float RAW_B = 0.60f;  // rssi -84 dBm

#if defined(GEN_CELL2_PULSAR)

int main(int argc, char** argv) {
    std::string dir = argc > 1 ? argv[1] : "out";
    Engine e;
    e.set("q", 5.0f);
    e.set("noiseMix", 0.0f);
    e.set("exciter", 2.0f);
    e.set("pulseWidth", 0.40f);
    e.set("outLP", 1200.0f);
    e.set("smooth", 1.5f);
    auto setTower = [&](float f0, float f1, float f2, float f3, float g1, float g2, float g3, float raw) {
        e.set("f0", f0);
        e.set("formant1_freq", f1);
        e.set("formant2_freq", f2);
        e.set("formant3_freq", f3);
        e.set("formant1_gain", g1);
        e.set("formant2_gain", g2);
        e.set("formant3_gain", g3);
        e.set("gain", levelOf(raw));
    };
    // t = 0: tower A (LTE ah, raw 0.25). In-DSP smoothers start from 0 -> fade/glide in over ~tau 1.5 s.
    setTower(LTE_F0, LTE_F1, LTE_F2, LTE_F3, 1.00f, 0.55f, 0.25f, RAW_A);
    std::vector<float> out;
    e.render(out, 10 * SR);
    // t = 10 s: tower B (NR ee, raw 0.60) -> formants, f0, gains and level glide with tau 1.5 s.
    setTower(NR_F0, NR_F1, NR_F2, NR_F3, 1.00f, 0.50f, 0.35f, RAW_B);
    e.render(out, 10 * SR);
    bool ok = saveAndReport(dir + "/cell2_pulsar_seq.wav", out);
    printWindowRms("cell2_pulsar_seq", out, 1.0);
    std::printf("cell2 pulsar seq %s (A LTE ah f0 65 raw 0.25: strength01 %.6f level %.6f; B NR ee f0 73 raw 0.60: strength01 %.6f level %.6f)\n",
                ok ? "OK" : "FAILED", strength01Of(RAW_A), levelOf(RAW_A), strength01Of(RAW_B), levelOf(RAW_B));
    return ok ? 0 : 1;
}

#elif defined(GEN_CELL2_MEMBRANE_SEQ)

int main(int argc, char** argv) {
    std::string dir = argc > 1 ? argv[1] : "out";
    Engine e;
    e.set("freqA", 147.0f);
    e.set("freqB", 196.0f);
    e.set("decay", 2.5f);
    e.set("brightness", 0.6f);
    e.set("gainA", membraneEffGain(RAW_A));   // 0.588492
    e.set("gainB", membraneEffGain(RAW_B));   // 0.995102
    std::vector<float> out;
    e.render(out, 20 * SR);
    bool ok = saveAndReport(dir + "/cell2_membrane_seq.wav", out);
    printWindowRms("cell2_membrane_seq", out, 1.0);
    std::printf("cell2 membrane seq %s (A 147 Hz raw 0.25 effGain %.6f; B 196 Hz raw 0.60 effGain %.6f; strikes 0.8/4.3/7.8 then 11.3/14.8/18.3 s)\n",
                ok ? "OK" : "FAILED", membraneEffGain(RAW_A), membraneEffGain(RAW_B));
    return ok ? 0 : 1;
}

#elif defined(GEN_CELL2_STATIC_PULSAR)

int main(int argc, char** argv) {
    std::string dir = argc > 1 ? argv[1] : "out";
    Engine e;
    const float gain = levelOf(RAW_B);  // strong-tower level 0.956828
    e.set("f0", 55.0f);
    e.set("formant1_freq", 730.0f * 55.0f / 73.0f);  // 550.0
    e.set("formant2_freq", 1090.0f * 55.0f / 73.0f); // 821.233
    e.set("formant3_freq", 2440.0f * 55.0f / 73.0f); // 1838.356
    e.set("formant1_gain", 1.00f);
    e.set("formant2_gain", 0.55f);
    e.set("formant3_gain", 0.25f);
    e.set("q", 5.0f);
    e.set("noiseMix", 0.0f);
    e.set("gain", gain);
    e.set("exciter", 2.0f);
    e.set("pulseWidth", 0.40f);
    e.set("outLP", 1200.0f);
    std::vector<float> out;
    e.render(out, 4 * SR);
    bool ok = saveAndReport(dir + "/cell2_static_pulsar_f0_55.wav", out);
    std::printf("cell2 static pulsar %s (f0 55 scaled 550/821.233/1838.356, gain %.6f = strong-tower LEVEL)\n",
                ok ? "OK" : "FAILED", gain);
    return ok ? 0 : 1;
}

#elif defined(GEN_CELL2_STATIC_MEMBRANE)

int main(int argc, char** argv) {
    std::string dir = argc > 1 ? argv[1] : "out";
    Engine e;
    e.set("freq", 196.0f);
    e.set("decay", 2.5f);
    e.set("brightness", 0.6f);
    e.set("gain", 0.8f);       // internal base gain, as in the app
    e.set("gate", 0.0f);
    std::vector<float> out;
    e.render(out, (int)(0.05f * SR));  // pre-roll (trigger frame 2205, same as membrane_196_d2p5)
    e.set("gate", 1.0f);
    e.render(out, (int)(0.02f * SR));  // 20 ms gate pulse
    e.set("gate", 0.0f);
    e.render(out, 3 * SR - (int)out.size());
    const float vg = 1.3f;             // velocity 1.0 * trim 1.3 (matched-peak static reference)
    for (float& s : out) s *= vg;      // equivalent to DSP gain 1.04 (external voice multiplier in app)
    bool ok = saveAndReport(dir + "/cell2_static_membrane_196.wav", out);
    std::printf("cell2 static membrane %s (196 Hz decay 2.5 gain 0.8 x vg 1.3 = gain 1.04, matched peak to pulsar static)\n",
                ok ? "OK" : "FAILED");
    return ok ? 0 : 1;
}

#endif
