// Minimal Faust host base types + UI zone map for the generated header-only DSP
// classes (same shim pattern as faust/harness.cpp). The generated classes expect
// dsp / UI / Meta in the global namespace and call UI::addHorizontalSlider with
// single-argument openVerticalBox(const char*).
#pragma once

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif

#include <cstring>

struct Meta {
    virtual ~Meta() = default;
    virtual void declare(const char*, const char*) {}
};

struct UI {
    virtual ~UI() = default;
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
    virtual ~dsp() = default;
};

// Records every FAUSTFLOAT* control zone by its label. 128 covers the largest
// instrument (wifi_additive: 5 globals + 32 partial freq/gain controls = 69).
struct ZoneMap : public UI {
    static constexpr int kMaxZones = 128;
    const char* names[kMaxZones] = {};
    FAUSTFLOAT* zones[kMaxZones] = {};
    int count = 0;

    void addHorizontalSlider(const char* label, FAUSTFLOAT* zone, FAUSTFLOAT, FAUSTFLOAT, FAUSTFLOAT, FAUSTFLOAT) override {
        if (count < kMaxZones) {
            names[count] = label;
            zones[count] = zone;
            ++count;
        }
    }
    void addButton(const char* label, FAUSTFLOAT* zone) override {
        if (count < kMaxZones) {
            names[count] = label;
            zones[count] = zone;
            ++count;
        }
    }

    FAUSTFLOAT* find(const char* name) const {
        if (name == nullptr) return nullptr;
        for (int i = 0; i < count; ++i) {
            if (names[i] != nullptr && std::strcmp(names[i], name) == 0) return zones[i];
        }
        return nullptr;
    }
};
