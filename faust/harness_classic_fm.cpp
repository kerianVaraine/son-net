// son-net classic_fm interim Classic voice probe harness (desktop only).
//
// Build from faust/:
//   g++ -O2 -std=c++17 harness_classic_fm.cpp -o out/harness_classic_fm.exe
// Run (from faust/):
//   out/harness_classic_fm.exe out | Tee-Object out/stats_classic_fm.txt
//
// Renders 2.50 s single-strike probes (44.1 kHz, 16-bit mono WAV) of
// faust/classic_fm.dsp (gen/classic_fm.cpp, class mydsp): pre-roll 0.05 s =
// frame 2205, 20 ms gate pulse at 2205..3086, decay 0.9 s, ratio 3.5,
// modDecay 0.35, gain 0.8 (host kBaseGain). Aligned with faust-mcp:
//   node cli render classic_fm.dsp --sr 44100 --param gate=0 --at 2205 gate=1
//     --at 3087 gate=0 --seconds 2.5 --describe centroid,decay:30 --param ...
// Variants: default (262 Hz idx 0.9 LP 1200), lab comparisons 330 Hz idx 0.9 /
// idx 0.2, old stored LP 600, longer decay 2.0, and 440 Hz.

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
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

#include "gen/classic_fm.cpp"

struct ZoneMap : public UI {
    std::map<std::string, FAUSTFLOAT*> zones;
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
            std::fprintf(stderr, "harness_classic_fm: control '%s' not found\n", name.c_str());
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
    std::vector<uint8_t> d;
    std::vector<uint8_t> h;
    const uint32_t dataBytes = (uint32_t)x.size() * 2;
    putTag(d, "RIFF"); put32(d, 36 + dataBytes); putTag(d, "WAVE");
    putTag(d, "fmt "); put32(d, 16); put16(d, 1); put16(d, 1);
    put32(d, SR); put32(d, SR * 2); put16(d, 2); put16(d, 16);
    putTag(d, "data"); put32(d, dataBytes);
    h.reserve(d.size() + x.size() * 2);
    h.insert(h.end(), d.begin(), d.end());
    for (float s : x) {
        double v = std::max(-1.0, std::min(1.0, (double)s));
        int16_t q = (int16_t)std::lround(v * 32767.0);
        put16(h, (uint16_t)q);
    }
    FILE* f = std::fopen(path.c_str(), "wb");
    if (!f) return false;
    const bool ok = std::fwrite(h.data(), 1, h.size(), f) == h.size();
    std::fclose(f);
    return ok;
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
    std::printf("%-42s dur=%5.2fs peak=%6.4f (%6.2f dBFS) rms=%6.4f (%6.2f dBFS) tail0.5s=%7.2f dBFS dc=%+.5f nonfinite=%ld over1.0=%ld\n",
                path.c_str(), (double)x.size() / SR, peak, db(peak), rms, db(rms), db(tailRms),
                dc / (double)std::max<size_t>(1, x.size()), nonfinite, over);
    return ok && nonfinite == 0;
}

struct Variant {
    const char* name;
    float freq;
    float brightness;
    float outLP;
    float decay;
};

int main(int argc, char** argv) {
    const std::string dir = argc > 1 ? argv[1] : "out";
    const Variant variants[] = {
        {"classic_fm_262_idx_high_lp1200.wav", 262.0f, 0.9f, 1200.0f, 0.9f},  // app default
        {"classic_fm_330_idx_high_lp1200.wav", 330.0f, 0.9f, 1200.0f, 0.9f},  // lab index-high
        {"classic_fm_330_idx_low_lp1200.wav", 330.0f, 0.2f, 1200.0f, 0.9f},
        {"classic_fm_330_idx_high_lp600.wav", 330.0f, 0.9f, 600.0f, 0.9f},    // old stored LP 600
        {"classic_fm_330_decay2_lp1200.wav", 330.0f, 0.9f, 1200.0f, 2.0f},
        {"classic_fm_440_idx_high_lp1200.wav", 440.0f, 0.9f, 1200.0f, 0.9f},
    };
    bool allOk = true;
    for (const Variant& v : variants) {
        Engine e;
        e.set("freq", v.freq);
        e.set("decay", v.decay);
        e.set("brightness", v.brightness);
        e.set("ratio", 3.5f);
        e.set("modDecay", 0.35f);
        e.set("gain", 0.8f);
        e.set("outLP", v.outLP);
        e.set("gate", 0.0f);
        std::vector<float> out;
        e.render(out, 2205);
        e.set("gate", 1.0f);
        e.render(out, 882);
        e.set("gate", 0.0f);
        e.render(out, 110250 - (int)out.size());
        allOk &= saveAndReport(dir + "/" + v.name, out);
    }
    std::printf("classic_fm renders %s\n", allOk ? "OK" : "FAILED");
    return allOk ? 0 : 1;
}
