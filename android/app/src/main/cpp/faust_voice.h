// Generic one-voice wrapper over a generated Faust DSP class.
// One concrete implementation per generated file (one TU each, class names
// uniqued with `faust -cn <Name>` at generation time). All methods are called on
// the JNI thread before the audio stream starts, except compute()/zone() access,
// which happen on the Oboe audio thread after init() (zone() pointers are
// cached by the engine before the stream starts).
#pragma once

#include "faust_dsp_shims.h"

class FaustVoice {
public:
    virtual ~FaustVoice() = default;

    // init + clear; must only be called while the audio stream is stopped.
    virtual void init(int sampleRate) = 0;

    // FAUSTFLOAT* zone for a control label, or nullptr. Safe to call any time;
    // the engine caches these pointers before starting the stream.
    virtual FAUSTFLOAT* zone(const char* name) = 0;

    // Renders `frames` mono samples into `out` (no inputs). Audio thread only.
    virtual void compute(int frames, float* out) = 0;
};

FaustVoice* createBleBarVoice();     // faust/ble_bar2.dsp (via BleBarDsp.h)
FaustVoice* createMembraneVoice();   // faust/cell_membrane.dsp
FaustVoice* createClassicVoice();    // faust/classic_fm.dsp (interim FM bell; was classic_ping)
FaustVoice* createWifiAdditiveVoice(); // faust/wifi_additive.dsp (continuous 16-partial chord)
FaustVoice* createCellPulsarVoice();   // faust/cell_pulsar_v3.dsp (continuous exc-c drone)
