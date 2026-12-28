/* ------------------------------------------------------------
author: "son-net spike"
name: "ble2_fm"
version: "0.1"
Code generated with Faust 2.95.5 (https://faust.grame.fr)
Compilation options: -lang cpp -fpga-mem-th 4 -ct 1 -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0
------------------------------------------------------------ */

#ifndef  __mydsp_H__
#define  __mydsp_H__

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif 

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <math.h>
#ifndef FAUST_INT_WRAP
#define FAUST_INT_WRAP
inline int faust_wrap_add(int a, int b) { return int((unsigned int)a + (unsigned int)b); }
inline int faust_wrap_sub(int a, int b) { return int((unsigned int)a - (unsigned int)b); }
inline int faust_wrap_mul(int a, int b) { return int((unsigned int)a * (unsigned int)b); }
#endif


#ifndef FAUSTCLASS 
#define FAUSTCLASS mydsp
#endif

#ifdef __APPLE__ 
#define exp10f __exp10f
#define exp10 __exp10
#endif

#if defined(_WIN32)
#define RESTRICT __restrict
#else
#define RESTRICT __restrict__
#endif


class mydsp : public dsp {
	
 private:
	
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fVec0[2];
	int iRec0[2];
	FAUSTFLOAT fHslider3;
	float fConst2;
	FAUSTFLOAT fHslider4;
	float fConst3;
	FAUSTFLOAT fHslider5;
	FAUSTFLOAT fHslider6;
	float fRec1[2];
	float fRec2[2];
	
 public:
	mydsp() {
	}
	
	mydsp(const mydsp&) = default;
	
	virtual ~mydsp() = default;
	
	mydsp& operator=(const mydsp&) = default;
	
	void metadata(Meta* m) { 
		m->declare("author", "son-net spike");
		m->declare("compile_options", "-lang cpp -fpga-mem-th 4 -ct 1 -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0");
		m->declare("description", "FM bell/marimba alternative instrument for BLE. Two-operator phase modulation: carrier sin(2*pi*f*t + idx(t)*sin(2*pi*f*ratio*t)), both phases restart on the gate rising edge. Amplitude envelope T60 = decay; modulator index envelope T60 = decay*modDecay decays faster than the amplitude (strike brightness transient -> clean sine tail). brightness = peak FM index (0 = pure sine), ratio = modulator/carrier (3.5 = inharmonic bell, 4 = marimba-ish), index capped so Carson sidebands stay below Nyquist.");
		m->declare("filename", "ble2_fm.dsp");
		m->declare("maths.lib/author", "GRAME");
		m->declare("maths.lib/copyright", "GRAME");
		m->declare("maths.lib/license", "LicenseRef-LGPL-2.1-or-later-with-Faust-exception");
		m->declare("maths.lib/name", "Faust Math Library");
		m->declare("maths.lib/version", "2.9.6");
		m->declare("name", "ble2_fm");
		m->declare("platform.lib/name", "Generic Platform Library");
		m->declare("platform.lib/version", "1.3.2");
		m->declare("version", "0.1");
	}

	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	
	static void classInit(int) {
	}
	
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, static_cast<float>(fSampleRate)));
		fConst1 = 1.0f / fConst0;
		fConst2 = 0.45f * fConst0;
		fConst3 = 6.9078f / fConst0;
	}
	
	virtual void instanceResetUserInterface() {
		fHslider0 = static_cast<FAUSTFLOAT>(0.8f);
		fHslider1 = static_cast<FAUSTFLOAT>(3.3e+02f);
		fHslider2 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider3 = static_cast<FAUSTFLOAT>(0.6f);
		fHslider4 = static_cast<FAUSTFLOAT>(3.5f);
		fHslider5 = static_cast<FAUSTFLOAT>(0.9f);
		fHslider6 = static_cast<FAUSTFLOAT>(0.35f);
	}
	
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = faust_wrap_add(l0, 1)) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = faust_wrap_add(l1, 1)) {
			iRec0[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = faust_wrap_add(l2, 1)) {
			fRec1[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = faust_wrap_add(l3, 1)) {
			fRec2[l3] = 0.0f;
		}
	}
	
	virtual void init(int sample_rate) {
		classInit(sample_rate);
		instanceInit(sample_rate);
	}
	
	virtual void instanceInit(int sample_rate) {
		instanceConstants(sample_rate);
		instanceResetUserInterface();
		instanceClear();
	}
	
	virtual mydsp* clone() {
		return new mydsp(*this);
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("ble2_fm");
		ui_interface->addHorizontalSlider("brightness", &fHslider3, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider5, "unit", "s");
		ui_interface->addHorizontalSlider("decay", &fHslider5, FAUSTFLOAT(0.9f), FAUSTFLOAT(0.05f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("freq", &fHslider1, FAUSTFLOAT(3.3e+02f), FAUSTFLOAT(8e+01f), FAUSTFLOAT(1.2e+03f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider0, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("gate", &fHslider2, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("modDecay", &fHslider6, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.05f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("ratio", &fHslider4, FAUSTFLOAT(3.5f), FAUSTFLOAT(0.5f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = 0.85f * static_cast<float>(fHslider0);
		float fSlow1 = static_cast<float>(fHslider1);
		float fSlow2 = fConst1 * fSlow1;
		float fSlow3 = static_cast<float>(fHslider2);
		float fSlow4 = static_cast<float>(fHslider4);
		float fSlow5 = static_cast<float>(fHslider3) * std::min<float>(6.0f, std::max<float>(0.0f, fConst2 / std::max<float>(fSlow1 * std::max<float>(fSlow4, 0.5f), 1.0f) + -1.0f));
		float fSlow6 = static_cast<float>(fHslider5);
		float fSlow7 = std::exp(-(fConst3 / std::max<float>(fSlow6 * static_cast<float>(fHslider6), 0.005f)));
		float fSlow8 = fConst1 * fSlow1 * fSlow4;
		float fSlow9 = std::exp(-(fConst3 / std::max<float>(fSlow6, 0.01f)));
		for (int i0 = 0; i0 < count; i0 = faust_wrap_add(i0, 1)) {
			fVec0[0] = fSlow3;
			int iTemp0 = fSlow3 > fVec0[1];
			iRec0[0] = faust_wrap_add(1, faust_wrap_mul(faust_wrap_sub(1, iTemp0), iRec0[1]));
			float fTemp1 = static_cast<float>(faust_wrap_add(-1, iRec0[0]));
			float fTemp2 = fSlow2 * fTemp1;
			float fTemp3 = static_cast<float>(iTemp0);
			fRec1[0] = fTemp3 + fSlow7 * fRec1[1];
			float fTemp4 = fSlow8 * fTemp1;
			fRec2[0] = fTemp3 + fSlow9 * fRec2[1];
			output0[i0] = static_cast<FAUSTFLOAT>(fSlow0 * std::sin(6.2831855f * (fTemp2 - std::floor(fTemp2)) + fSlow5 * fRec1[0] * std::sin(6.2831855f * (fTemp4 - std::floor(fTemp4)))) * fRec2[0]);
			fVec0[1] = fVec0[0];
			iRec0[1] = iRec0[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
		}
	}

};

#endif
