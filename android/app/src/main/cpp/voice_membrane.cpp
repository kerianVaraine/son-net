// Generated from faust/cell_membrane.dsp with:
//   faust -lang cpp -cn MembraneDsp -o MembraneDsp.h cell_membrane.dsp
#include "faust_voice.h"
#include "faust_gen/MembraneDsp.h"

namespace {
class MembraneVoice final : public FaustVoice {
    MembraneDsp d_;
    ZoneMap ui_;
public:
    MembraneVoice() {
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

FaustVoice* createMembraneVoice() { return new MembraneVoice(); }
