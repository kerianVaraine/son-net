// Generated from faust/wifi_additive.dsp with:
//   faust -lang cpp -cn WifiAdditiveDsp -o WifiAdditiveDsp.h wifi_additive.dsp
#include "faust_voice.h"
#include "faust_gen/WifiAdditiveDsp.h"

namespace {
class WifiAdditiveVoice final : public FaustVoice {
    WifiAdditiveDsp d_;
    ZoneMap ui_;
public:
    WifiAdditiveVoice() {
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

FaustVoice* createWifiAdditiveVoice() { return new WifiAdditiveVoice(); }
