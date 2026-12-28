// Generated from faust/classic_fm.dsp with:
//   faust -lang cpp -cn ClassicFmDsp -o ClassicFmDsp.h classic_fm.dsp
// INTERIM Classic voice: FM bell from the ble2_fm index-high example plus a
// post output lowpass (outLP). Replaces the classic_ping voice class; the
// pool mechanics (4 voices, steal, 5 ms attack/fade), ratio/modDecay constants
// (3.5 / 0.35) and zone wiring live in faust_engine.cpp.
#include "faust_voice.h"
#include "faust_gen/ClassicFmDsp.h"

namespace {
class ClassicVoice final : public FaustVoice {
    ClassicFmDsp d_;
    ZoneMap ui_;
public:
    ClassicVoice() {
        d_.init(44100);
        ui_.count = 0;
        d_.buildUserInterface(&ui_);
        d_.instanceClear();
    }
    void init(int sampleRate) override {
        d_.init(sampleRate);
        ui_.count = 0;
        d_.buildUserInterface(&ui_);
        d_.instanceClear();
    }
    FAUSTFLOAT* zone(const char* name) override { return ui_.find(name); }
    void compute(int frames, float* out) override {
        FAUSTFLOAT* outputs[1] = {out};
        d_.compute(frames, nullptr, outputs);
    }
};
}  // namespace

FaustVoice* createClassicVoice() { return new ClassicVoice(); }
