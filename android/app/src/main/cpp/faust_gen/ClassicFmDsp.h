/* ------------------------------------------------------------
author: "son-net spike"
name: "classic_fm"
version: "0.1"
Code generated with Faust 2.95.5 (https://faust.grame.fr)
Compilation options: -lang cpp -fpga-mem-th 4 -ct 1 -cn ClassicFmDsp -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0
------------------------------------------------------------ */

#ifndef  __ClassicFmDsp_H__
#define  __ClassicFmDsp_H__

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
#define FAUSTCLASS ClassicFmDsp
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


class ClassicFmDsp : public dsp {
	
 private:
	
	int fSampleRate;
	float fConst0;
	float fConst1;
	FAUSTFLOAT fHslider0;
	float fConst2;
	FAUSTFLOAT fHslider1;
	float fConst3;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	float fVec0[2];
	int iRec2[2];
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fHslider5;
	float fConst4;
	FAUSTFLOAT fHslider6;
	FAUSTFLOAT fHslider7;
	float fRec3[2];
	float fRec4[2];
	float fRec0[2];
	float fRec1[2];
	
 public:
	ClassicFmDsp() {
	}
	
	ClassicFmDsp(const ClassicFmDsp&) = default;
	
	virtual ~ClassicFmDsp() = default;
	
	ClassicFmDsp& operator=(const ClassicFmDsp&) = default;
	
	void metadata(Meta* m) { 
		m->declare("author", "son-net spike");
		m->declare("compile_options", "-lang cpp -fpga-mem-th 4 -ct 1 -cn ClassicFmDsp -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0");
		m->declare("description", "INTERIM Classic BT voice (undecided between classic2_soft / classic2_reso): FM bell copied from the BLE lab ble2_fm.dsp index-high example (2-operator phase modulation, carrier + index(t)*modulator at ratio 3.5, modDecay 0.35; both phases restart on the gate rising edge; brightness = peak FM index scaled by the Carson guard; amplitude envelope T60 = decay). Adds a post output lowpass control outLP (default 1200 Hz) after the FM stage; the host maps the existing Classic LP cutoff setting onto outLP and keeps ratio/modDecay fixed (not exposed in the app). Interim status: swap this DSP + ClassicFmDsp.h if the user picks soft/reso pings later.");
		m->declare("filename", "classic_fm.dsp");
		m->declare("filters.lib/lowpass0_highpass1:author", "Julius O. Smith III");
		m->declare("filters.lib/lowpass0_highpass1:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/lowpass0_highpass1:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/lowpass:author", "Julius O. Smith III");
		m->declare("filters.lib/lowpass:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/lowpass:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/name", "Faust Filters Library");
		m->declare("filters.lib/svf:author", "Oleg Nesterov");
		m->declare("filters.lib/svf:copyright", "Copyright (C) 2020 Oleg Nesterov <oleg@redhat.com>");
		m->declare("filters.lib/svf:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/version", "1.13.7");
		m->declare("maths.lib/author", "GRAME");
		m->declare("maths.lib/copyright", "GRAME");
		m->declare("maths.lib/license", "LicenseRef-LGPL-2.1-or-later-with-Faust-exception");
		m->declare("maths.lib/name", "Faust Math Library");
		m->declare("maths.lib/version", "2.9.6");
		m->declare("name", "classic_fm");
		m->declare("platform.lib/name", "Generic Platform Library");
		m->declare("platform.lib/version", "1.3.2");
		m->declare("routes.lib/name", "Faust Signal Routing Library");
		m->declare("routes.lib/version", "1.4.1");
		m->declare("signals.lib/name", "Faust Routing Library");
		m->declare("signals.lib/version", "1.8.3");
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
		fConst1 = 3.1415927f / fConst0;
		fConst2 = 0.45f * fConst0;
		fConst3 = 1.0f / fConst0;
		fConst4 = 6.9078f / fConst0;
	}
	
	virtual void instanceResetUserInterface() {
		fHslider0 = static_cast<FAUSTFLOAT>(1.2e+03f);
		fHslider1 = static_cast<FAUSTFLOAT>(0.8f);
		fHslider2 = static_cast<FAUSTFLOAT>(262.0f);
		fHslider3 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider4 = static_cast<FAUSTFLOAT>(0.9f);
		fHslider5 = static_cast<FAUSTFLOAT>(3.5f);
		fHslider6 = static_cast<FAUSTFLOAT>(0.9f);
		fHslider7 = static_cast<FAUSTFLOAT>(0.35f);
	}
	
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = faust_wrap_add(l0, 1)) {
			fVec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = faust_wrap_add(l1, 1)) {
			iRec2[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = faust_wrap_add(l2, 1)) {
			fRec3[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = faust_wrap_add(l3, 1)) {
			fRec4[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = faust_wrap_add(l4, 1)) {
			fRec0[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = faust_wrap_add(l5, 1)) {
			fRec1[l5] = 0.0f;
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
	
	virtual ClassicFmDsp* clone() {
		return new ClassicFmDsp(*this);
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("classic_fm");
		ui_interface->addHorizontalSlider("brightness", &fHslider4, FAUSTFLOAT(0.9f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider6, "unit", "s");
		ui_interface->addHorizontalSlider("decay", &fHslider6, FAUSTFLOAT(0.9f), FAUSTFLOAT(0.05f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("freq", &fHslider2, FAUSTFLOAT(262.0f), FAUSTFLOAT(8e+01f), FAUSTFLOAT(1.2e+03f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider1, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("gate", &fHslider3, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("modDecay", &fHslider7, FAUSTFLOAT(0.35f), FAUSTFLOAT(0.05f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("outLP", &fHslider0, FAUSTFLOAT(1.2e+03f), FAUSTFLOAT(3e+02f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("ratio", &fHslider5, FAUSTFLOAT(3.5f), FAUSTFLOAT(0.5f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * std::min<float>(static_cast<float>(fHslider0), fConst2), 1.5676547f)));
		float fSlow1 = fSlow0 + 1.4142135f;
		float fSlow2 = fSlow0 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * fSlow1 + 1.0f));
		float fSlow3 = 2.0f * fSlow2;
		float fSlow4 = 0.85f * static_cast<float>(fHslider1);
		float fSlow5 = static_cast<float>(fHslider2);
		float fSlow6 = fConst3 * fSlow5;
		float fSlow7 = static_cast<float>(fHslider3);
		float fSlow8 = static_cast<float>(fHslider5);
		float fSlow9 = static_cast<float>(fHslider4) * std::min<float>(6.0f, std::max<float>(0.0f, fConst2 / std::max<float>(fSlow5 * std::max<float>(fSlow8, 0.5f), 1.0f) + -1.0f));
		float fSlow10 = static_cast<float>(fHslider6);
		float fSlow11 = std::exp(-(fConst4 / std::max<float>(fSlow10 * static_cast<float>(fHslider7), 0.005f)));
		float fSlow12 = fConst3 * fSlow5 * fSlow8;
		float fSlow13 = std::exp(-(fConst4 / std::max<float>(fSlow10, 0.01f)));
		float fSlow14 = 2.0f * fSlow0;
		for (int i0 = 0; i0 < count; i0 = faust_wrap_add(i0, 1)) {
			fVec0[0] = fSlow7;
			int iTemp0 = fSlow7 > fVec0[1];
			iRec2[0] = faust_wrap_add(1, faust_wrap_mul(faust_wrap_sub(1, iTemp0), iRec2[1]));
			float fTemp1 = static_cast<float>(faust_wrap_add(-1, iRec2[0]));
			float fTemp2 = fSlow6 * fTemp1;
			float fTemp3 = static_cast<float>(iTemp0);
			fRec3[0] = fTemp3 + fSlow11 * fRec3[1];
			float fTemp4 = fSlow12 * fTemp1;
			fRec4[0] = fTemp3 + fSlow13 * fRec4[1];
			float fTemp5 = fSlow4 * std::sin(6.2831855f * (fTemp2 - std::floor(fTemp2)) + fSlow9 * fRec3[0] * std::sin(6.2831855f * (fTemp4 - std::floor(fTemp4)))) * fRec4[0] - (fSlow1 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fSlow3 * fTemp5;
			float fTemp6 = fRec0[1] + fSlow2 * fTemp5;
			fRec1[0] = fRec1[1] + fSlow14 * fTemp6;
			output0[i0] = static_cast<FAUSTFLOAT>(fRec1[1] + fSlow0 * fTemp6);
			fVec0[1] = fVec0[0];
			iRec2[1] = iRec2[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}

};

#endif
