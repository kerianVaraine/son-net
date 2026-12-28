// Generated from faust/cell_pulsar_v3.dsp with:
//   faust -lang cpp -cn CellPulsarDsp -o CellPulsarDsp.h cell_pulsar_v3.dsp
// Continuous cell drone voice (exciter 2 near-additive, host forces exciter=2,
// noiseMix=0 at init; parameter glides are done host-side in the engine).
#include "faust_voice.h"
#include "faust_gen/CellPulsarDsp.h"

namespace {
class CellPulsarVoice final : public FaustVoice {
    CellPulsarDsp d_;
    ZoneMap ui_;
public:
    CellPulsarVoice() {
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

FaustVoice* createCellPulsarVoice() { return new CellPulsarVoice(); }
