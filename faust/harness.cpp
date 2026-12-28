// son-net Faust spike - tiny offline render harness (desktop, no external libs).
// Build (from faust/):
//   g++ -O2 -std=c++17 -DGEN_BAR      harness.cpp -o out/harness_bar.exe
//   g++ -O2 -std=c++17 -DGEN_PULSAR   harness.cpp -o out/harness_pulsar.exe
//   g++ -O2 -std=c++17 -DGEN_PULSAR2  harness.cpp -o out/harness_pulsar2.exe
//   g++ -O2 -std=c++17 -DGEN_MEMBRANE harness.cpp -o out/harness_membrane.exe
//   g++ -O2 -std=c++17 -DGEN_BAR2     harness.cpp -o out/harness_bar2.exe
// Run (from faust/):
//   out/harness_bar.exe out ; out/harness_pulsar.exe out ; out/harness_pulsar2.exe out
//   out/harness_membrane.exe out ; out/harness_bar2.exe out
//
// Includes the Faust-generated header-only class (mydsp) after defining the minimal
// faust base types it expects (dsp, UI, Meta; FAUSTFLOAT). The generated code has no
// UI implementation of its own, so ZoneMap below collects FAUSTFLOAT* zones by label:
// parameter changes are then plain stores to those zones (same thing any Faust host
// does through its UI object).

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

#if defined(GEN_BAR)
#include "gen/ble_bar.cpp"
#elif defined(GEN_PULSAR)
#include "gen/cell_pulsar.cpp"
#elif defined(GEN_PULSAR2)
#include "gen/cell_pulsar_v2.cpp"
#elif defined(GEN_MEMBRANE)
#include "gen/cell_membrane.cpp"
#elif defined(GEN_BAR2)
#include "gen/ble_bar2.cpp"
#elif defined(GEN_PULSAR3)
#include "gen/cell_pulsar_v3.cpp"
#elif defined(GEN_MEMBRANE3)
#include "gen/cell_membrane.cpp"
#elif defined(GEN_CLASSIC)
#include "gen/classic_ping.cpp"
#elif defined(GEN_WIFI)
#include "gen/wifi_additive.cpp"
#elif defined(GEN_CLASSIC2_SOFT)
#include "gen/classic2_soft.cpp"
#elif defined(GEN_CLASSIC2_RESO)
#include "gen/classic2_reso.cpp"
#elif defined(GEN_CLASSIC2_REF)
#include "gen/classic_ping.cpp"
#else
#error "compile with -DGEN_BAR, -DGEN_PULSAR, -DGEN_PULSAR2, -DGEN_MEMBRANE, -DGEN_BAR2, -DGEN_PULSAR3, -DGEN_MEMBRANE3, -DGEN_CLASSIC, -DGEN_WIFI, -DGEN_CLASSIC2_SOFT, -DGEN_CLASSIC2_RESO or -DGEN_CLASSIC2_REF"
#endif

// ---------------- UI shim: remembers every slider zone by its label ----------------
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
            std::fprintf(stderr, "harness: control '%s' not found in generated DSP\n", name.c_str());
            std::exit(2);
        }
        *it->second = (FAUSTFLOAT)v;
    }
    // Appends nframes of mono output to `out`.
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

// ---------------- minimal 16-bit PCM mono WAV writer ----------------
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

// ---------------- stats + save ----------------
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
// Shared bar note renderer: ble_bar (v1, no material slider) and ble_bar2 (material 0..2).
#if defined(GEN_BAR) || defined(GEN_BAR2)
static std::vector<float> barNote(float freq, float decay, float brightness, float seconds, float material) {
    Engine e;
    e.set("freq", freq);
    e.set("decay", decay);
    e.set("brightness", brightness);
    e.set("gain", 0.8f);
#if defined(GEN_BAR2)
    e.set("material", material);
#else
    (void)material;
#endif
    e.set("gate", 0.0f);
    std::vector<float> out;
    e.render(out, (int)(0.05f * SR));          // pre-roll
    e.set("gate", 1.0f);
    e.render(out, (int)(0.02f * SR));          // 20 ms gate pulse: rising edge fires the strike
    e.set("gate", 0.0f);
    e.render(out, (int)(seconds * SR) - (int)out.size());
    return out;
}
#endif

// =====================================================================================
#if defined(GEN_BAR)

int main(int argc, char** argv) {
    std::string dir = argc > 1 ? argv[1] : "out";
    bool allOk = true;
    struct Cfg { const char* file; float freq, decay, brightness; };
    const Cfg cfgs[] = {
        {"ble_bar_220.wav", 220, 0.9f, 0.6f},
        {"ble_bar_330.wav", 330, 0.9f, 0.6f},
        {"ble_bar_440.wav", 440, 0.9f, 0.6f},
        {"ble_bar_330_T60_0p25.wav", 330, 0.25f, 0.6f},
        {"ble_bar_330_T60_2p0.wav", 330, 2.0f, 0.6f},
        {"ble_bar_330_bright_0p15.wav", 330, 0.9f, 0.15f},
        {"ble_bar_330_bright_0p95.wav", 330, 0.9f, 0.95f},
    };
    std::vector<float> demo;
    for (const Cfg& c : cfgs) {
        auto x = barNote(c.freq, c.decay, c.brightness, 2.5f, 0.0f);
        allOk &= saveAndReport(dir + "/" + c.file, x);
        auto seg = barNote(c.freq, c.decay, c.brightness, 1.8f, 0.0f);
        fadeEdges(seg, (int)(0.04f * SR));
        demo.insert(demo.end(), seg.begin(), seg.end());
    }
    allOk &= saveAndReport(dir + "/ble_bar_demo.wav", demo);
    std::printf("bar renders %s\n", allOk ? "OK" : "FAILED");
    return allOk ? 0 : 1;
}

// =====================================================================================
#elif defined(GEN_BAR2)

int main(int argc, char** argv) {
    std::string dir = argc > 1 ? argv[1] : "out";
    bool allOk = true;
    const char* mats[] = {"marimba", "vibraphone", "metal"};
    const float freqs[] = {220, 330, 440};
    std::vector<float> demo;
    for (int m = 0; m < 3; ++m) {
        for (float f : freqs) {
            auto x = barNote(f, 0.9f, 0.6f, 2.5f, (float)m);
            allOk &= saveAndReport(dir + "/bar2_" + mats[m] + "_" + std::to_string((int)f) + ".wav", x);
            auto seg = barNote(f, 0.9f, 0.6f, 1.8f, (float)m);
            fadeEdges(seg, (int)(0.04f * SR));
            demo.insert(demo.end(), seg.begin(), seg.end());
        }
    }
    allOk &= saveAndReport(dir + "/bar2_demo2.wav", demo);
    // Nyquist-clamp probe: marimba at the top of the freq range (1200*29.6 = 35520 Hz > 0.45*SR)
    auto hi = barNote(1200.0f, 0.9f, 0.6f, 2.5f, 0.0f);
    allOk &= saveAndReport(dir + "/bar2_marimba_1200.wav", hi);
    std::printf("bar2 renders %s\n", allOk ? "OK" : "FAILED");
    return allOk ? 0 : 1;
}

// =====================================================================================
#elif defined(GEN_PULSAR)

struct Vowel {
    const char* name;
    float f0, f1, f2, f3, g1, g2, g3;
};
// Formant targets: "ah" 730/1090/2440, "ee" 270/2290/3010, "oo" 300/870/2240.
static const Vowel VOWELS[] = {
    {"ah", 73, 730, 1090, 2440, 1.00f, 0.55f, 0.25f},
    {"ee", 98, 270, 2290, 3010, 1.00f, 0.50f, 0.35f},
    {"oo", 82, 300, 870, 2240, 1.00f, 0.45f, 0.22f},
};

static std::vector<float> pulsarSeg(const Vowel& v, float seconds, float noiseMix = 0.15f) {
    Engine e;
    e.set("f0", v.f0);
    e.set("formant1_freq", v.f1);
    e.set("formant2_freq", v.f2);
    e.set("formant3_freq", v.f3);
    e.set("formant1_gain", v.g1);
    e.set("formant2_gain", v.g2);
    e.set("formant3_gain", v.g3);
    e.set("q", 10.0f);
    e.set("noiseMix", noiseMix);
    e.set("gain", 0.7f);
    std::vector<float> out;
    e.render(out, (int)(seconds * SR));
    return out;
}

int main(int argc, char** argv) {
    std::string dir = argc > 1 ? argv[1] : "out";
    bool allOk = true;
    const int N = 4 * SR;       // 4 s segments
    const int F = SR / 4;       // 0.25 s equal-power crossfade
    std::vector<std::vector<float>> segs;
    for (const Vowel& v : VOWELS) {
        auto x = pulsarSeg(v, 4.0f);
        allOk &= saveAndReport(dir + "/cell_pulsar_" + v.name + ".wav", x);
        segs.push_back(x);
    }
    // demo: ah -> ee -> oo, segments overlap by F samples; equal-power (sin/cos) fades.
    std::vector<float> demo(3 * (size_t)N - 2 * (size_t)F, 0.0f);
    for (int k = 0; k < 3; ++k) {
        size_t off = (size_t)k * (N - F);
        for (int i = 0; i < N; ++i) {
            float g = 1.0f;
            if (k > 0 && i < F) g *= std::sin(0.5f * 3.14159265f * i / F);
            if (k < 2 && i >= N - F) g *= std::cos(0.5f * 3.14159265f * (i - (N - F)) / F);
            demo[off + i] += segs[k][i] * g;
        }
    }
    allOk &= saveAndReport(dir + "/cell_pulsar_demo.wav", demo);
    // Extra audition file: "ah" with breath fully open (noiseMix = 1.0), proves the control is wired.
    allOk &= saveAndReport(dir + "/cell_pulsar_ah_breath_1p0.wav", pulsarSeg(VOWELS[0], 4.0f, 1.0f));
    std::printf("pulsar renders %s\n", allOk ? "OK" : "FAILED");
    return allOk ? 0 : 1;
}

// =====================================================================================
#elif defined(GEN_PULSAR2)

struct Vowel2 {
    const char* name;
    float f0, f1, f2, f3, g1, g2, g3, q;
};
// Formant targets as v1 ("ah" 730/1090/2440, "ee" 270/2290/3010, "oo" 300/870/2240);
// lowered-Q presets ah q=5, ee q=6, oo q=5; breath off (noiseMix=0); outLP 1200 Hz.
static const Vowel2 VOWELS2[] = {
    {"ah", 73, 730, 1090, 2440, 1.00f, 0.55f, 0.25f, 5.0f},
    {"ee", 98, 270, 2290, 3010, 1.00f, 0.50f, 0.35f, 6.0f},
    {"oo", 82, 300, 870, 2240, 1.00f, 0.45f, 0.22f, 5.0f},
};

static std::vector<float> pulsarV2Seg(const Vowel2& v, float exciter, float noiseMix,
                                      float pulseWidth, float q, float outLP, float seconds) {
    Engine e;
    e.set("f0", v.f0);
    e.set("formant1_freq", v.f1);
    e.set("formant2_freq", v.f2);
    e.set("formant3_freq", v.f3);
    e.set("formant1_gain", v.g1);
    e.set("formant2_gain", v.g2);
    e.set("formant3_gain", v.g3);
    e.set("q", q);
    e.set("noiseMix", noiseMix);
    e.set("gain", 0.7f);
    e.set("exciter", exciter);
    e.set("pulseWidth", pulseWidth);
    e.set("outLP", outLP);
    std::vector<float> out;
    e.render(out, (int)(seconds * SR));
    return out;
}

int main(int argc, char** argv) {
    std::string dir = argc > 1 ? argv[1] : "out";
    bool allOk = true;
    const float DUR = 4.0f;
    const Vowel2& ah = VOWELS2[0];
    const Vowel2& ee = VOWELS2[1];
    const char* excName[3] = {"a", "b", "c"};
    // Main matrix: exciter 0/1/2 x ah/ee presets (defaults: pulseWidth 0.40, noiseMix 0, outLP 1200).
    for (int ex = 0; ex < 3; ++ex) {
        for (int vi = 0; vi < 2; ++vi) {
            const Vowel2& v = VOWELS2[vi];
            auto x = pulsarV2Seg(v, (float)ex, 0.0f, 0.40f, v.q, 1200.0f, DUR);
            allOk &= saveAndReport(dir + "/pulsar_v2_" + v.name + "_exc_" + excName[ex] + ".wav", x);
        }
    }
    // Diagnostic A/B renders (ah preset) isolating the three static sources:
    //  1) v1like: exciter 0 @ 9 % duty, q 10, breath 0.15, outLP 12000 (wide open) ~= v1 render.
    allOk &= saveAndReport(dir + "/pulsar_v2_diag_v1like.wav",
                           pulsarV2Seg(ah, 0.0f, 0.15f, 0.09f, 10.0f, 12000.0f, DUR));
    //  2) pulse-width A/B (q 10, no breath, no LP): 9 % vs 40 %.
    allOk &= saveAndReport(dir + "/pulsar_v2_diag_a_pw09_q10_noLP.wav",
                           pulsarV2Seg(ah, 0.0f, 0.0f, 0.09f, 10.0f, 12000.0f, DUR));
    allOk &= saveAndReport(dir + "/pulsar_v2_diag_a_pw40_q10_noLP.wav",
                           pulsarV2Seg(ah, 0.0f, 0.0f, 0.40f, 10.0f, 12000.0f, DUR));
    //  3) breath A/B: exciter b ah with noiseMix 0.15 vs main matrix pulsar_v2_ah_exc_b.wav (0).
    allOk &= saveAndReport(dir + "/pulsar_v2_diag_b_breath.wav",
                           pulsarV2Seg(ah, 1.0f, 0.15f, 0.40f, 5.0f, 1200.0f, DUR));
    //  4) Q A/B: exciter 0 @ 40 % q 10 vs main matrix pulsar_v2_ah_exc_a.wav (q 5), both breath 0.
    allOk &= saveAndReport(dir + "/pulsar_v2_diag_a_q10.wav",
                           pulsarV2Seg(ah, 0.0f, 0.0f, 0.40f, 10.0f, 1200.0f, DUR));
    std::printf("pulsar v2 renders %s\n", allOk ? "OK" : "FAILED");
    return allOk ? 0 : 1;
}

// =====================================================================================
#elif defined(GEN_MEMBRANE)

static std::vector<float> membraneStrike(float freq, float decay, float brightness, float seconds) {
    Engine e;
    e.set("freq", freq);
    e.set("decay", decay);
    e.set("brightness", brightness);
    e.set("gain", 0.8f);
    e.set("gate", 0.0f);
    std::vector<float> out;
    e.render(out, (int)(0.05f * SR));          // pre-roll
    e.set("gate", 1.0f);
    e.render(out, (int)(0.02f * SR));          // 20 ms gate pulse: rising edge fires the strike
    e.set("gate", 0.0f);
    e.render(out, (int)(seconds * SR) - (int)out.size());
    return out;
}

int main(int argc, char** argv) {
    std::string dir = argc > 1 ? argv[1] : "out";
    bool allOk = true;
    const float freqs[] = {73, 98, 123};
    for (float f : freqs) {
        auto x = membraneStrike(f, 2.5f, 0.6f, 4.0f);
        allOk &= saveAndReport(dir + "/membrane_" + std::to_string((int)f) + ".wav", x);
    }
    std::printf("membrane renders %s\n", allOk ? "OK" : "FAILED");
    return allOk ? 0 : 1;
}

// =====================================================================================
#elif defined(GEN_PULSAR3)

// v3 pulsar: copy of v2 with exciter default 2; renders lower f0 with ah formants
// transposed proportionally (x f0/73) plus one control render with unscaled formants.
// Same gain staging / preset as v2 ah exc_c (q 5, gains 1/0.55/0.25, noiseMix 0,
// gain 0.7, exciter 2, outLP 1200, 4.0 s).
static std::vector<float> pulsarV3Seg(float f0, float f1, float f2, float f3, float seconds) {
    Engine e;
    e.set("f0", f0);
    e.set("formant1_freq", f1);
    e.set("formant2_freq", f2);
    e.set("formant3_freq", f3);
    e.set("formant1_gain", 1.00f);
    e.set("formant2_gain", 0.55f);
    e.set("formant3_gain", 0.25f);
    e.set("q", 5.0f);
    e.set("noiseMix", 0.0f);
    e.set("gain", 0.7f);
    e.set("exciter", 2.0f);
    e.set("pulseWidth", 0.40f);
    e.set("outLP", 1200.0f);
    std::vector<float> out;
    e.render(out, (int)(seconds * SR));
    return out;
}

int main(int argc, char** argv) {
    std::string dir = argc > 1 ? argv[1] : "out";
    bool allOk = true;
    const float DUR = 4.0f;
    const char* nm[5] = {
        "pulsar_v3_f0_73_ah_scaled.wav",      // ref: same params as pulsar_v2_ah_exc_c.wav
        "pulsar_v3_f0_65_ah_scaled.wav",
        "pulsar_v3_f0_55_ah_scaled.wav",
        "pulsar_v3_f0_49_ah_scaled.wav",
        "pulsar_v3_f0_55_ah_unscaled.wav",    // control: fixed ah formants 730/1090/2440
    };
    const float f0s[4] = {73.0f, 65.0f, 55.0f, 49.0f};
    const float base[3] = {730.0f, 1090.0f, 2440.0f};
    for (int i = 0; i < 4; ++i) {
        float k = f0s[i] / 73.0f;
        auto x = pulsarV3Seg(f0s[i], base[0] * k, base[1] * k, base[2] * k, DUR);
        allOk &= saveAndReport(dir + "/" + nm[i], x);
    }
    allOk &= saveAndReport(dir + "/" + nm[4], pulsarV3Seg(55.0f, 730.0f, 1090.0f, 2440.0f, DUR));
    std::printf("pulsar v3 renders %s\n", allOk ? "OK" : "FAILED");
    return allOk ? 0 : 1;
}

// =====================================================================================
#elif defined(GEN_MEMBRANE3)

// Membrane higher-pitch matrix (same DSP as v2; brightness default 0.6, gain 0.8):
// fundamentals 110 / 147 / 196 / 220 Hz x decays 1.2 s / 2.5 s, 3.0 s each, + demo sequence.
static std::vector<float> membraneStrike3(float freq, float decay, float brightness, float seconds) {
    Engine e;
    e.set("freq", freq);
    e.set("decay", decay);
    e.set("brightness", brightness);
    e.set("gain", 0.8f);
    e.set("gate", 0.0f);
    std::vector<float> out;
    e.render(out, (int)(0.05f * SR));          // pre-roll (trigger frame 2205, same as v2)
    e.set("gate", 1.0f);
    e.render(out, (int)(0.02f * SR));          // 20 ms gate pulse: rising edge fires the strike
    e.set("gate", 0.0f);
    e.render(out, (int)(seconds * SR) - (int)out.size());
    return out;
}

int main(int argc, char** argv) {
    std::string dir = argc > 1 ? argv[1] : "out";
    bool allOk = true;
    const float freqs[] = {110, 147, 196, 220};
    const float decays[] = {1.2f, 2.5f};
    const char* dtag[] = {"d1p2", "d2p5"};
    std::vector<float> demo;
    for (float f : freqs) {
        for (int di = 0; di < 2; ++di) {
            auto x = membraneStrike3(f, decays[di], 0.6f, 3.0f);
            std::string name = "membrane_" + std::to_string((int)f) + "_" + dtag[di] + ".wav";
            allOk &= saveAndReport(dir + "/" + name, x);
            demo.insert(demo.end(), x.begin(), x.end());
        }
    }
    allOk &= saveAndReport(dir + "/membrane_demo3.wav", demo);
    std::printf("membrane v3 renders %s\n", allOk ? "OK" : "FAILED");
    return allOk ? 0 : 1;
}

// =====================================================================================
#elif defined(GEN_CLASSIC)

// classic_ping: metal modal bank + 12 ms raised-cosine attack + post lowpass (default 600 Hz),
// gain 0.6 conservative. Same 0.05 s pre-roll / 20 ms gate pulse as bar/membrane (trigger frame 2205).
static std::vector<float> classicNote(float freq, float decay, float brightness, float lp, float seconds) {
    Engine e;
    e.set("freq", freq);
    e.set("decay", decay);
    e.set("brightness", brightness);
    e.set("lp", lp);
    e.set("gain", 0.6f);
    e.set("gate", 0.0f);
    std::vector<float> out;
    e.render(out, (int)(0.05f * SR));          // pre-roll
    e.set("gate", 1.0f);
    e.render(out, (int)(0.02f * SR));          // 20 ms gate pulse: rising edge fires the strike
    e.set("gate", 0.0f);
    e.render(out, (int)(seconds * SR) - (int)out.size());
    return out;
}

int main(int argc, char** argv) {
    std::string dir = argc > 1 ? argv[1] : "out";
    bool allOk = true;
    const float freqs[] = {196, 262, 330};
    std::vector<float> demo;
    for (float f : freqs) {
        auto x = classicNote(f, 0.9f, 0.6f, 600.0f, 2.5f);
        allOk &= saveAndReport(dir + "/classic_ping_" + std::to_string((int)f) + ".wav", x);
        demo.insert(demo.end(), x.begin(), x.end());
    }
    // sparse demo sequence: 196 -> 262 -> 330 Hz, strikes 2.5 s apart (7.5 s total)
    allOk &= saveAndReport(dir + "/classic_ping_demo.wav", demo);
    std::printf("classic ping renders %s\n", allOk ? "OK" : "FAILED");
    return allOk ? 0 : 1;
}

// =====================================================================================
#elif defined(GEN_WIFI)

// WiFi additive chord desktop proof (faust/wifi_additive.dsp).
// Static apartment-like snapshot A (6 partials, mapper-normalised gains; freqs follow
// Mapper.partialTargets: 2412 MHz x1/x2/x3 -> 241.2/482.4/723.6, 2427 -> 242.7,
// 2462 -> 246.2, 5180 -> 518.0 Hz; norm = 0.25/sqrt(6) = 0.10206; RSSI-curve raw gains:
// -58/-64/-70/-76 dBm -> clamp 1.0 -> 0.102; -95 dBm -> 0.75 -> 0.077; -102 dBm -> 0.501 -> 0.051).
struct WifiSlot { float f, g; };
static const WifiSlot WIFI_A[6] = {
    {241.2f, 0.102f}, {482.4f, 0.102f}, {723.6f, 0.102f},
    {518.0f, 0.102f}, {242.7f, 0.077f}, {246.2f, 0.051f},
};
// All-ones extreme: 16 distinct partials, all gains 1.0, norm 1, softclip asymptote 0.95.
static const float WIFI_EXTREME_F[16] = {
    241.2f, 242.7f, 246.2f, 300.0f, 350.0f, 400.0f, 450.0f, 482.4f,
    518.0f, 550.0f, 600.0f, 650.0f, 700.0f, 723.6f, 800.0f, 900.0f,
};
// Harmonic stack: 241.2 Hz x 1..8 (same-MHz collision stack), equal gains 0.25/sqrt(8) ~= 0.088.
static const float WIFI_HARM8_F[8] = {
    241.2f, 482.4f, 723.6f, 964.8f, 1206.0f, 1447.2f, 1688.4f, 1929.6f,
};
// 32-partial realistic snapshot: 8 MHz groups x harmonics 1..4 (2412..2484 MHz -> 241.2..248.4 Hz),
// mapper-normalised gains 0.25/sqrt(32) ~= 0.044 (last three weaker: 0.039, 0.035, 0.031).
static const float WIFI32_F[32] = {
    241.2f, 482.4f, 723.6f, 964.8f, 241.7f, 483.4f, 725.1f, 966.8f,
    242.7f, 485.4f, 728.1f, 970.8f, 243.7f, 487.4f, 731.1f, 974.8f,
    245.2f, 490.4f, 735.6f, 980.8f, 246.2f, 492.4f, 738.6f, 984.8f,
    247.2f, 494.4f, 741.6f, 988.8f, 248.4f, 496.8f, 745.2f, 993.6f,
};
static const float WIFI32_G[32] = {
    0.044f, 0.044f, 0.044f, 0.044f, 0.044f, 0.044f, 0.044f, 0.044f,
    0.044f, 0.044f, 0.044f, 0.044f, 0.044f, 0.044f, 0.044f, 0.044f,
    0.044f, 0.044f, 0.044f, 0.044f, 0.044f, 0.044f, 0.044f, 0.044f,
    0.044f, 0.044f, 0.044f, 0.044f, 0.044f, 0.039f, 0.035f, 0.031f,
};

static void wifiSetSnapshot(Engine& e, const WifiSlot* slots, int n, int fromSlot) {
    for (int i = 0; i < n; ++i) {
        const int p = fromSlot + i + 1;
        if (p > 16) break;
        e.set("p" + std::to_string(p) + "f", slots[i].f);
        e.set("p" + std::to_string(p) + "g", slots[i].g);
    }
}

int main(int argc, char** argv) {
    std::string dir = argc > 1 ? argv[1] : "out";
    bool allOk = true;

    // 1) static snapshot, smooth 0.2 s (fast settle), 4 s.
    {
        Engine e;
        e.set("smooth", 0.2f);
        e.set("brightness", 12000.0f);
        e.set("headroom", 0.5f);
        e.set("norm", 1.0f);
        e.set("gain", 1.0f);
        wifiSetSnapshot(e, WIFI_A, 6, 0);
        std::vector<float> out;
        e.render(out, 4 * SR);
        allOk &= saveAndReport(dir + "/wifi_additive_static_smooth0p2.wav", out);
    }
    // 2) static snapshot, smooth 3 s (slow swell from zero), 6 s.
    {
        Engine e;
        e.set("smooth", 3.0f);
        e.set("brightness", 12000.0f);
        e.set("headroom", 0.5f);
        e.set("norm", 1.0f);
        e.set("gain", 1.0f);
        wifiSetSnapshot(e, WIFI_A, 6, 0);
        std::vector<float> out;
        e.render(out, 6 * SR);
        allOk &= saveAndReport(dir + "/wifi_additive_static_smooth3.wav", out);
    }
    // 3) step change at t = 1 s, smooth 3 s: initial 3 quiet partials -> step to snapshot A
    //    (6 partials with stronger gains). Windowed RMS printed to show the smooth swell.
    {
        Engine e;
        e.set("smooth", 3.0f);
        e.set("brightness", 12000.0f);
        e.set("headroom", 0.5f);
        e.set("norm", 1.0f);
        e.set("gain", 1.0f);
        // freqs set at t=0 (they glide with tau=3 s too); initial gains quiet on first 3 slots.
        const WifiSlot init[6] = {
            {241.2f, 0.020f}, {482.4f, 0.020f}, {723.6f, 0.020f},
            {518.0f, 0.000f}, {242.7f, 0.000f}, {246.2f, 0.000f},
        };
        for (int i = 0; i < 6; ++i) {
            e.set("p" + std::to_string(i + 1) + "f", init[i].f);
            e.set("p" + std::to_string(i + 1) + "g", init[i].g);
        }
        std::vector<float> out;
        e.render(out, SR);  // t = 0..1 s
        wifiSetSnapshot(e, WIFI_A, 6, 0);  // step gains at t = 1 s
        e.render(out, 6 * SR);  // t = 1..7 s
        allOk &= saveAndReport(dir + "/wifi_additive_step_smooth3.wav", out);
        // windowed RMS (250 ms windows), 28 windows over 7 s.
        const int win = SR / 4;
        std::printf("wifi step windowRmsDb (0.25 s windows, 28 windows):");
        for (int w = 0; w + win <= (int)out.size(); w += win) {
            double s2 = 0;
            for (int i = 0; i < win; ++i) s2 += (double)out[w + i] * out[w + i];
            double rms = std::sqrt(s2 / win);
            double db = rms > 0 ? 20.0 * std::log10(rms) : -999.0;
            std::printf(" %.1f", db);
        }
        std::printf("\n");
    }
    // 4) all-gains-1 extreme (16 partials x gain 1.0, headroom 0.5, norm 1, smooth 0.2),
    //    4 s: equal-power auto-norm + golden phase spread must keep peak well below 1.
    {
        Engine e;
        e.set("smooth", 0.2f);
        e.set("brightness", 12000.0f);
        e.set("headroom", 0.5f);
        e.set("norm", 1.0f);
        e.set("gain", 1.0f);
        for (int i = 0; i < 16; ++i) {
            e.set("p" + std::to_string(i + 1) + "f", WIFI_EXTREME_F[i]);
            e.set("p" + std::to_string(i + 1) + "g", 1.0f);
        }
        std::vector<float> out;
        e.render(out, 4 * SR);
        allOk &= saveAndReport(dir + "/wifi_additive_extreme_all_ones.wav", out);
    }
    // 5) harmonic stack 241.2 Hz x1..x8, equal gains 0.088 (phase-spread production DSP).
    {
        Engine e;
        e.set("smooth", 0.2f);
        e.set("brightness", 12000.0f);
        e.set("headroom", 0.5f);
        e.set("norm", 1.0f);
        e.set("gain", 1.0f);
        for (int i = 0; i < 8; ++i) {
            e.set("p" + std::to_string(i + 1) + "f", WIFI_HARM8_F[i]);
            e.set("p" + std::to_string(i + 1) + "g", 0.088f);
        }
        std::vector<float> out;
        e.render(out, 4 * SR);
        allOk &= saveAndReport(dir + "/wifi_additive_harmonic_stack8.wav", out);
    }
    // 6) 32-partial realistic snapshot (smooth 0.2 s, 4 s).
    {
        Engine e;
        e.set("smooth", 0.2f);
        e.set("brightness", 12000.0f);
        e.set("headroom", 0.5f);
        e.set("norm", 1.0f);
        e.set("gain", 1.0f);
        for (int i = 0; i < 32; ++i) {
            e.set("p" + std::to_string(i + 1) + "f", WIFI32_F[i]);
            e.set("p" + std::to_string(i + 1) + "g", WIFI32_G[i]);
        }
        std::vector<float> out;
        e.render(out, 4 * SR);
        allOk &= saveAndReport(dir + "/wifi_additive_static32_smooth0p2.wav", out);
    }
    // 7) 32-partial all-gains-1 extreme (headroom 0.5, norm 1, smooth 0.2, 4 s):
    //    auto-norm + phase spread must keep peak < 0.9 (analytic bound H*sqrt(32)=0.707).
    {
        Engine e;
        e.set("smooth", 0.2f);
        e.set("brightness", 12000.0f);
        e.set("headroom", 0.5f);
        e.set("norm", 1.0f);
        e.set("gain", 1.0f);
        for (int i = 0; i < 32; ++i) {
            e.set("p" + std::to_string(i + 1) + "f", WIFI32_F[i]);
            e.set("p" + std::to_string(i + 1) + "g", 1.0f);
        }
        std::vector<float> out;
        e.render(out, 4 * SR);
        allOk &= saveAndReport(dir + "/wifi_additive_extreme32_all_ones.wav", out);
    }
    std::printf("wifi additive renders %s\n", allOk ? "OK" : "FAILED");
    return allOk ? 0 : 1;
}
#endif

// =====================================================================================
// classic2 device-class pitch demos (additive modes; all earlier modes untouched).
// Builds (from faust/):
//   g++ -O2 -std=c++17 -DGEN_CLASSIC2_SOFT harness.cpp -o out/classic2_harness_soft.exe
//   g++ -O2 -std=c++17 -DGEN_CLASSIC2_RESO harness.cpp -o out/classic2_harness_reso.exe
//   g++ -O2 -std=c++17 -DGEN_CLASSIC2_REF  harness.cpp -o out/classic2_harness_ref.exe
// Each renders ONE 20.05 s sparse demo with the identical strike pattern and velocities:
//   strike k triggers at frame 2205 + k*110250 (0.05 s pre-roll, then every 2.5 s),
//   gate high for 882 frames (20 ms).  Device classes -> pitch: audio 196, phone 262,
//   computer 330, wearables 392 Hz.
//     k: 0 audio 196 v1.00 | 1 phone 262 v0.70 | 2 computer 330 v0.85 | 3 wearables 392 v0.60
//        4 wearables 392 v0.75 | 5 computer 330 v0.55 | 6 phone 262 v0.90 | 7 audio 196 v0.65
//   velocity -> gain = gainDefault(0.6) * v * scale ; brightness = 0.6*(0.55 + 0.45*v).
//   Two passes: pass 1 (scale 1) measures the peak; pass 2 re-renders with
//   scale = 0.45 / peak so every demo peaks at ~0.45.  gain is a linear post-multiplier,
//   so pass 2 == pass 1 * scale sample for sample.  Strike k's controls are written
//   100 frames before its gate edge (the previous tail is < -60 dB by then).  renderTimed
//   cuts compute blocks exactly at control events, matching MCP --at FRAME NAME=VALUE.
// Extra stats vs saveAndReport():
//   centroid  = whole-window power-weighted spectral centroid, faustprobe --describe
//               centroid definition (2048-pt Hann, hop 1024, bins 2..1023, k*bin weights)
//   decay30   = faustprobe --describe decay:30 (10 ms mean-square envelope frames from the
//               loudest frame until energy <= peak*1e-3; "NaN" if never reached)
//   dominant  = whole-window max power bin; lastAbove-60 as in faust-mcp measure.js
#if defined(GEN_CLASSIC2_SOFT) || defined(GEN_CLASSIC2_RESO) || defined(GEN_CLASSIC2_REF)

#if defined(GEN_CLASSIC2_SOFT)
#define C2_NAME "classic2_soft"
#define C2_FILE "classic2_soft_demo.wav"
#define C2_GAIN 0.6f
#define C2_LP 500.0f
#define C2_DROOP 0
#elif defined(GEN_CLASSIC2_RESO)
#define C2_NAME "classic2_reso"
#define C2_FILE "classic2_reso_demo.wav"
#define C2_GAIN 0.6f
#define C2_LP 900.0f
#define C2_DROOP 1
#elif defined(GEN_CLASSIC2_REF)
#define C2_NAME "classic_ping_ref"
#define C2_FILE "classic2_ref_demo.wav"
#define C2_GAIN 0.6f
#define C2_LP 600.0f
#define C2_DROOP 0
#endif

static const double C2_PI = 3.14159265358979323846;

struct C2Strike { const char* cls; float freq, vel; };
static const C2Strike C2_PATTERN[8] = {
    {"audio",     196.0f, 1.00f},
    {"phone",     262.0f, 0.70f},
    {"computer",  330.0f, 0.85f},
    {"wearables", 392.0f, 0.60f},
    {"wearables", 392.0f, 0.75f},
    {"computer",  330.0f, 0.55f},
    {"phone",     262.0f, 0.90f},
    {"audio",     196.0f, 0.65f},
};
static const int C2_PRE = (int)(0.05f * SR);            // 2205
static const int C2_STEP = (int)(2.5f * SR);            // 110250
static const int C2_PULSE = (int)(0.02f * SR);          // 882
static const int C2_LEAD = 100;                         // param write 100 frames before gate edge
static const int C2_N = 8;
static const int C2_FRAMES = C2_PRE + C2_N * C2_STEP;   // 884205 frames = 20.05 s

static float c2Brightness(float vel) { return 0.6f * (0.55f + 0.45f * vel); }

struct C2Event { int frame; int kind; int k; float value; };  // kind 0 = strike params, 1 = gate

static std::vector<C2Event> c2Events() {
    std::vector<C2Event> ev;
    for (int k = 0; k < C2_N; ++k) {
        int f = C2_PRE + k * C2_STEP;
        ev.push_back({f - C2_LEAD, 0, k, 0.0f});
        ev.push_back({f, 1, k, 1.0f});
        ev.push_back({f + C2_PULSE, 1, k, 0.0f});
    }
    return ev;
}

static void c2Apply(Engine& e, const C2Event& ev, float scale) {
    if (ev.kind == 0) {
        const C2Strike& s = C2_PATTERN[ev.k];
        e.set("freq", s.freq);
        e.set("brightness", c2Brightness(s.vel));
        e.set("gain", C2_GAIN * s.vel * scale);
#if C2_DROOP
        e.set("droop", 0.3f);
#endif
    } else {
        e.set("gate", ev.value);
    }
}

static std::vector<float> c2Render(float scale) {
    Engine e;
    e.set("decay", 0.9f);
    e.set("lp", C2_LP);
    e.set("gate", 0.0f);
    std::vector<C2Event> evs = c2Events();
    c2Apply(e, evs[0], scale);          // initial = strike 0 params (same as its event)
    std::vector<float> out;
    out.reserve(C2_FRAMES);
    float buf[256];
    FAUSTFLOAT* outputs[1] = { buf };
    size_t ei = 0;
    int pos = 0;
    while (pos < C2_FRAMES) {
        while (ei < evs.size() && evs[ei].frame == pos) { c2Apply(e, evs[ei], scale); ++ei; }
        int nextFrame = (ei < evs.size()) ? evs[ei].frame : C2_FRAMES;
        int n = std::min(256, std::min(nextFrame - pos, C2_FRAMES - pos));
        if (n <= 0) { std::fprintf(stderr, "harness: bad event frame %d at pos %d\n", nextFrame, pos); std::exit(3); }
        e.d.compute(n, nullptr, outputs);
        out.insert(out.end(), buf, buf + n);
        pos += n;
    }
    return out;
}

// ---------------- stats matching faustprobe's describe/centroid/decay definitions ----------------
static void c2Fft(std::vector<double>& re, std::vector<double>& im) {
    int n = (int)re.size();
    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) { std::swap(re[i], re[j]); std::swap(im[i], im[j]); }
    }
    for (int len = 2; len <= n; len <<= 1) {
        double a = -2.0 * C2_PI / len;
        for (int i = 0; i < n; i += len) {
            for (int k = 0; k < len / 2; ++k) {
                double c = std::cos(a * k), s = std::sin(a * k);
                int p = i + k, q = i + k + len / 2;
                double ur = re[p], ui = im[p];
                double vr = re[q] * c - im[q] * s;
                double vi = re[q] * s + im[q] * c;
                re[p] = ur + vr; im[p] = ui + vi;
                re[q] = ur - vr; im[q] = ui - vi;
            }
        }
    }
}

struct C2Stats { double centroid, decay30, domHz, lastAbove60; };

static C2Stats c2Analyze(const std::vector<float>& x) {
    C2Stats st = { 0, 0, 0, 0 };
    // whole-window centroid + dominant: 2048-pt Hann frames, hop 1024 (faustprobe centroid)
    const int n = 2048;
    std::vector<double> hann(n), power(n / 2, 0.0);
    for (int i = 0; i < n; ++i) hann[i] = 0.5 - 0.5 * std::cos(2.0 * C2_PI * i / n);
    for (long start = 0; start + n <= (long)x.size(); start += n / 2) {
        std::vector<double> re(n, 0.0), im(n, 0.0);
        for (int i = 0; i < n; ++i) re[i] = hann[i] * (double)x[start + i];
        c2Fft(re, im);
        for (int k = 0; k < n / 2; ++k) power[k] += re[k] * re[k] + im[k] * im[k];
    }
    const double bin = (double)SR / n;
    double total = 0.0, weighted = 0.0, domP = -1.0;
    int domK = 1;
    for (int k = 2; k < n / 2; ++k) { total += power[k]; weighted += power[k] * k * bin; }
    for (int k = 2; k < n / 2; ++k) if (power[k] > domP) { domP = power[k]; domK = k; }
    st.centroid = total > 0 ? weighted / total : NAN;
    st.domHz = domK * bin;
    // last sample above peak*1e-3 (faust-mcp measure.js)
    double peak = 0;
    for (float v : x) peak = std::max(peak, std::fabs((double)v));
    long last = -1;
    if (peak > 0) {
        double thr = peak * 1e-3;
        for (long i = (long)x.size() - 1; i >= 0; --i) if (std::fabs((double)x[i]) > thr) { last = i; break; }
    }
    st.lastAbove60 = (double)(last + 1) / SR;
    // decay:30 (faustprobe describe.js): 10 ms mean-square frames from the loudest frame
    int hop = (int)std::lround(0.01 * SR);   // 441
    std::vector<double> env;
    for (long start = 0; start + hop <= (long)x.size(); start += hop) {
        double e2 = 0;
        for (int i = 0; i < hop; ++i) e2 += (double)x[start + i] * x[start + i];
        env.push_back(e2 / hop);
    }
    long pf = 0;
    double pe = 0;
    for (long k = 0; k < (long)env.size(); ++k) if (env[k] > pe) { pe = env[k]; pf = k; }
    st.decay30 = NAN;
    if (pe > 0) {
        double floorE = pe * 1e-3;   // 10^(-30/10)
        for (long k = pf; k < (long)env.size(); ++k)
            if (env[k] <= floorE) { st.decay30 = (double)(k - pf) * hop / SR; break; }
    }
    return st;
}

int main(int argc, char** argv) {
    std::string dir = argc > 1 ? argv[1] : "out";
    bool allOk = true;
    // Pass 1 nominal (scale 1) -> peak; pass 2 peak-matched to 0.45.
    auto x1 = c2Render(1.0f);
    double peak1 = 0;
    for (float v : x1) peak1 = std::max(peak1, std::fabs((double)v));
    float scale = peak1 > 0 ? (float)(0.45 / peak1) : 1.0f;
    auto x = c2Render(scale);
    allOk &= saveAndReport(dir + "/" + C2_FILE, x);
    C2Stats st = c2Analyze(x);
    double finalPeak = 0;
    for (float v : x) finalPeak = std::max(finalPeak, std::fabs((double)v));
    std::printf("classic2 demo variant=%s frames=%zu (%.2f s) pattern=8 strikes every 2.5 s: "
                "audio196 v1.00, phone262 v0.70, computer330 v0.85, wearables392 v0.60, "
                "wearables392 v0.75, computer330 v0.55, phone262 v0.90, audio196 v0.65\n",
                C2_NAME, x.size(), (double)x.size() / SR);
    std::printf("classic2 %s pass1peak=%.5f gainScale=%.6f finalPeak=%.5f centroid=%.1f Hz "
                "decay30=%.4f s dominant=%.1f Hz lastAbove-60=%.3f s\n",
                C2_NAME, peak1, scale, finalPeak, st.centroid, st.decay30, st.domHz, st.lastAbove60);
    std::printf("classic2 %s perStrike (k class freq vel gain peak):", C2_NAME);
    for (int k = 0; k < C2_N; ++k) {
        int f0 = C2_PRE + k * C2_STEP;
        int f1 = std::min<int>((int)x.size(), f0 + C2_STEP);
        float p = 0;
        for (int i = f0; i < f1; ++i) p = std::max(p, std::fabs(x[i]));
        std::printf(" [%d %s %.0f v%.2f g=%.9g p=%.4f]", k, C2_PATTERN[k].cls,
                    C2_PATTERN[k].freq, C2_PATTERN[k].vel, C2_GAIN * C2_PATTERN[k].vel * scale, p);
    }
    std::printf("\nclassic2 %s renders %s\n", C2_NAME, allOk ? "OK" : "FAILED");
    return allOk ? 0 : 1;
}

#endif
