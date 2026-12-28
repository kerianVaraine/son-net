/* ------------------------------------------------------------
author: "son-net spike"
name: "ble_bar2"
version: "0.2"
Code generated with Faust 2.95.5 (https://faust.grame.fr)
Compilation options: -lang cpp -fpga-mem-th 4 -ct 1 -cn BleBarDsp -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0
------------------------------------------------------------ */

#ifndef  __BleBarDsp_H__
#define  __BleBarDsp_H__

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif 

/* link with : "" */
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
#define FAUSTCLASS BleBarDsp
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

static float BleBarDsp_faustpower2_f(float value_f) {
	return value_f * value_f;
}

class BleBarDsp : public dsp {
	
 private:
	
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	float fRec0[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	FAUSTFLOAT fHslider2;
	float fConst2;
	FAUSTFLOAT fHslider3;
	float fConst3;
	float fConst4;
	FAUSTFLOAT fHslider4;
	int iRec4[2];
	float fConst5;
	float fConst6;
	float fConst7;
	float fConst8;
	float fConst9;
	float fRec5[2];
	float fConst10;
	float fRec6[2];
	float fRec2[2];
	float fRec3[2];
	FAUSTFLOAT fHslider5;
	float fVec0[2];
	float fConst11;
	float fRec7[2];
	float fVec1[2];
	float fRec1[2];
	float fRec8[2];
	float fRec9[2];
	float fRec10[2];
	float fRec11[2];
	float fRec12[2];
	float fRec13[2];
	float fRec14[2];
	float fRec15[2];
	
 public:
	BleBarDsp() {
	}
	
	BleBarDsp(const BleBarDsp&) = default;
	
	virtual ~BleBarDsp() = default;
	
	BleBarDsp& operator=(const BleBarDsp&) = default;
	
	void metadata(Meta* m) { 
		m->declare("author", "son-net spike");
		m->declare("compile_options", "-lang cpp -fpga-mem-th 4 -ct 1 -cn BleBarDsp -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0");
		m->declare("description", "Modal struck bar v2 for BLE events. Same gate-edge noise-burst exciter as ble_bar (v1 untouched); `material` selects marimba (1:4:10 tuned bar), vibraphone (1:4:10 tuned, mellower upper modes, longer decay) or metal/free-free beam (1:2.756:5.404:8.933:13.344). Mode frequencies clamp to 0.45*SR.");
		m->declare("filename", "ble_bar2.dsp");
		m->declare("filters.lib/highpass:author", "Julius O. Smith III");
		m->declare("filters.lib/highpass:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/highpass:license", "LicenseRef-STK-4.3");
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
		m->declare("name", "ble_bar2");
		m->declare("noises.lib/name", "Faust Noise Generator Library");
		m->declare("noises.lib/version", "1.9.3");
		m->declare("physmodels.lib/name", "Faust Physical Models Library");
		m->declare("physmodels.lib/version", "1.2.15");
		m->declare("platform.lib/name", "Generic Platform Library");
		m->declare("platform.lib/version", "1.3.2");
		m->declare("routes.lib/name", "Faust Signal Routing Library");
		m->declare("routes.lib/version", "1.4.1");
		m->declare("signals.lib/name", "Faust Routing Library");
		m->declare("signals.lib/version", "1.8.3");
		m->declare("version", "0.2");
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
		fConst1 = 3.4538777f / fConst0;
		fConst2 = 3.1415927f / fConst0;
		fConst3 = 0.45f * fConst0;
		fConst4 = 11025.0f / fConst0;
		fConst5 = std::tan(std::max<float>(0.0f, std::min<float>(125.663704f / fConst0, 1.5676547f)));
		fConst6 = -1.4142135f - fConst5;
		fConst7 = fConst5 + 1.4142135f;
		fConst8 = fConst5 * std::min<float>(3.4028235e+38f, 1.0f / (fConst5 * fConst7 + 1.0f));
		fConst9 = 2.0f * fConst8;
		fConst10 = 2.0f * fConst5;
		fConst11 = std::exp(-(1151.3f / fConst0));
	}
	
	virtual void instanceResetUserInterface() {
		fHslider0 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider1 = static_cast<FAUSTFLOAT>(0.8f);
		fHslider2 = static_cast<FAUSTFLOAT>(0.9f);
		fHslider3 = static_cast<FAUSTFLOAT>(3.3e+02f);
		fHslider4 = static_cast<FAUSTFLOAT>(0.6f);
		fHslider5 = static_cast<FAUSTFLOAT>(0.0f);
	}
	
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = faust_wrap_add(l0, 1)) {
			fRec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = faust_wrap_add(l1, 1)) {
			iRec4[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = faust_wrap_add(l2, 1)) {
			fRec5[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = faust_wrap_add(l3, 1)) {
			fRec6[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = faust_wrap_add(l4, 1)) {
			fRec2[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = faust_wrap_add(l5, 1)) {
			fRec3[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = faust_wrap_add(l6, 1)) {
			fVec0[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = faust_wrap_add(l7, 1)) {
			fRec7[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = faust_wrap_add(l8, 1)) {
			fVec1[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = faust_wrap_add(l9, 1)) {
			fRec1[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = faust_wrap_add(l10, 1)) {
			fRec8[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = faust_wrap_add(l11, 1)) {
			fRec9[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = faust_wrap_add(l12, 1)) {
			fRec10[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = faust_wrap_add(l13, 1)) {
			fRec11[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = faust_wrap_add(l14, 1)) {
			fRec12[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = faust_wrap_add(l15, 1)) {
			fRec13[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = faust_wrap_add(l16, 1)) {
			fRec14[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = faust_wrap_add(l17, 1)) {
			fRec15[l17] = 0.0f;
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
	
	virtual BleBarDsp* clone() {
		return new BleBarDsp(*this);
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("ble_bar2");
		ui_interface->addHorizontalSlider("brightness", &fHslider4, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("decay", &fHslider2, FAUSTFLOAT(0.9f), FAUSTFLOAT(0.05f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider3, "unit", "Hz");
		ui_interface->addHorizontalSlider("freq", &fHslider3, FAUSTFLOAT(3.3e+02f), FAUSTFLOAT(8e+01f), FAUSTFLOAT(1.2e+03f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider1, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("gate", &fHslider5, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("material", &fHslider0, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(1.0f));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = static_cast<float>(fHslider0);
		int iSlow1 = fSlow0 < 0.5f;
		int iSlow2 = fSlow0 < 1.5f;
		float fSlow3 = ((iSlow1) ? 0.4f : ((iSlow2) ? 0.42f : 0.32f)) * static_cast<float>(fHslider1);
		float fSlow4 = static_cast<float>(fHslider2) * ((iSlow1) ? 1.0f : ((iSlow2) ? 2.0f : 1.6f));
		float fSlow5 = tanhf(fConst1 / std::max<float>(fSlow4, 0.01f));
		float fSlow6 = BleBarDsp_faustpower2_f(fSlow5);
		float fSlow7 = static_cast<float>(fHslider3);
		float fSlow8 = fSlow6 + BleBarDsp_faustpower2_f(std::sin(fConst2 * std::min<float>(fSlow7, fConst3))) * (1.0f - fSlow6);
		float fSlow9 = BleBarDsp_faustpower2_f(fSlow5 + 1.0f);
		float fSlow10 = std::min<float>(4.0f * (fSlow8 / fSlow9), 3.4028235e+38f);
		float fSlow11 = std::min<float>(fConst4 * (fSlow9 / fSlow8), 3.4028235e+38f);
		float fSlow12 = static_cast<float>(fHslider4);
		float fSlow13 = BleBarDsp_faustpower2_f(fSlow12);
		float fSlow14 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * (static_cast<float>(((iSlow1) ? 600 : ((iSlow2) ? 400 : 1000))) + fSlow13 * static_cast<float>(((iSlow1) ? 9000 : ((iSlow2) ? 5000 : 12000)))), 1.5676547f)));
		float fSlow15 = fSlow14 + 1.4142135f;
		float fSlow16 = fSlow14 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow14 * fSlow15 + 1.0f));
		float fSlow17 = 2.0f * fSlow16;
		float fSlow18 = 2.0f * fSlow14;
		float fSlow19 = static_cast<float>(fHslider5);
		float fSlow20 = std::min<float>(fSlow5 / fSlow8, 3.4028235e+38f) + 1.0f;
		float fSlow21 = tanhf(fConst1 / std::max<float>(fSlow4 * ((iSlow1) ? 0.65f : 0.85f), 0.01f));
		float fSlow22 = BleBarDsp_faustpower2_f(fSlow21);
		float fSlow23 = fSlow22 + BleBarDsp_faustpower2_f(std::sin(fConst2 * std::min<float>(fSlow7 * ((iSlow1) ? 3.99f : ((iSlow2) ? 4.0f : 2.756f)), fConst3))) * (1.0f - fSlow22);
		float fSlow24 = BleBarDsp_faustpower2_f(fSlow21 + 1.0f);
		float fSlow25 = std::min<float>(4.0f * (fSlow23 / fSlow24), 3.4028235e+38f);
		float fSlow26 = std::min<float>(fConst4 * fSlow12 * ((iSlow1) ? 0.42f : ((iSlow2) ? 0.3f : 0.5f)) * (fSlow24 / fSlow23), 3.4028235e+38f);
		float fSlow27 = std::min<float>(fSlow21 / fSlow23, 3.4028235e+38f) + 1.0f;
		float fSlow28 = tanhf(fConst1 / std::max<float>(fSlow4 * ((iSlow1) ? 0.42f : ((iSlow2) ? 0.65f : 0.7f)), 0.01f));
		float fSlow29 = BleBarDsp_faustpower2_f(fSlow28);
		float fSlow30 = fSlow29 + BleBarDsp_faustpower2_f(std::sin(fConst2 * std::min<float>(fSlow7 * ((iSlow1) ? 10.15f : ((iSlow2) ? 1e+01f : 5.404f)), fConst3))) * (1.0f - fSlow29);
		float fSlow31 = BleBarDsp_faustpower2_f(fSlow28 + 1.0f);
		float fSlow32 = std::min<float>(4.0f * (fSlow30 / fSlow31), 3.4028235e+38f);
		float fSlow33 = std::min<float>(fConst4 * ((iSlow1) ? 0.2f : ((iSlow2) ? 0.12f : 0.3f)) * std::pow(fSlow12, 1.5f) * (fSlow31 / fSlow30), 3.4028235e+38f);
		float fSlow34 = std::min<float>(fSlow28 / fSlow30, 3.4028235e+38f) + 1.0f;
		float fSlow35 = tanhf(fConst1 / std::max<float>(fSlow4 * ((iSlow1) ? 0.28f : ((iSlow2) ? 0.5f : 0.55f)), 0.01f));
		float fSlow36 = BleBarDsp_faustpower2_f(fSlow35);
		float fSlow37 = fSlow36 + BleBarDsp_faustpower2_f(std::sin(fConst2 * std::min<float>(fSlow7 * ((iSlow1) ? 18.2f : ((iSlow2) ? 18.2f : 8.933f)), fConst3))) * (1.0f - fSlow36);
		float fSlow38 = BleBarDsp_faustpower2_f(fSlow35 + 1.0f);
		float fSlow39 = std::min<float>(4.0f * (fSlow37 / fSlow38), 3.4028235e+38f);
		float fSlow40 = std::min<float>(fConst4 * ((iSlow1) ? 0.09f : ((iSlow2) ? 0.05f : 0.18f)) * fSlow13 * (fSlow38 / fSlow37), 3.4028235e+38f);
		float fSlow41 = std::min<float>(fSlow35 / fSlow37, 3.4028235e+38f) + 1.0f;
		float fSlow42 = tanhf(fConst1 / std::max<float>(fSlow4 * ((iSlow1) ? 0.18f : ((iSlow2) ? 0.4f : 0.45f)), 0.01f));
		float fSlow43 = BleBarDsp_faustpower2_f(fSlow42);
		float fSlow44 = fSlow43 + BleBarDsp_faustpower2_f(std::sin(fConst2 * std::min<float>(fSlow7 * ((iSlow1) ? 29.6f : ((iSlow2) ? 29.6f : 13.344f)), fConst3))) * (1.0f - fSlow43);
		float fSlow45 = BleBarDsp_faustpower2_f(fSlow42 + 1.0f);
		float fSlow46 = std::min<float>(4.0f * (fSlow44 / fSlow45), 3.4028235e+38f);
		float fSlow47 = std::min<float>(fConst4 * ((iSlow1) ? 0.04f : ((iSlow2) ? 0.02f : 0.1f)) * std::pow(fSlow12, 2.5f) * (fSlow45 / fSlow44), 3.4028235e+38f);
		float fSlow48 = std::min<float>(fSlow42 / fSlow44, 3.4028235e+38f) + 1.0f;
		for (int i0 = 0; i0 < count; i0 = faust_wrap_add(i0, 1)) {
			fRec0[0] = fRec0[1] + fRec1[1];
			iRec4[0] = faust_wrap_add(12345, faust_wrap_mul(1103515245, iRec4[1]));
			float fTemp0 = 4.656613e-10f * static_cast<float>(iRec4[0]);
			float fTemp1 = fTemp0 - (fConst7 * fRec5[1] + fRec6[1]);
			fRec5[0] = fRec5[1] + fConst9 * fTemp1;
			float fTemp2 = fRec5[1] + fConst8 * fTemp1;
			fRec6[0] = fRec6[1] + fConst10 * fTemp2;
			float fTemp3 = fTemp0 + fConst6 * fTemp2 - (fRec6[1] + fSlow15 * fRec2[1] + fRec3[1]);
			fRec2[0] = fRec2[1] + fSlow17 * fTemp3;
			float fTemp4 = fRec2[1] + fSlow16 * fTemp3;
			fRec3[0] = fRec3[1] + fSlow18 * fTemp4;
			fVec0[0] = fSlow19;
			fRec7[0] = static_cast<float>(fSlow19 > fVec0[1]) + fConst11 * fRec7[1];
			float fTemp5 = (fRec3[1] + fSlow14 * fTemp4) * fRec7[0];
			fVec1[0] = fTemp5;
			float fTemp6 = fTemp5 + fVec1[1];
			fRec1[0] = fRec1[1] + fSlow10 * (0.5f * fSlow11 * fTemp6 - (fRec0[1] + fRec1[1] * fSlow20));
			fRec8[0] = fRec8[1] + fRec9[1];
			fRec9[0] = fRec9[1] + fSlow25 * (0.5f * fTemp6 * fSlow26 - (fRec8[1] + fRec9[1] * fSlow27));
			fRec10[0] = fRec10[1] + fRec11[1];
			fRec11[0] = fRec11[1] + fSlow32 * (0.5f * fTemp6 * fSlow33 - (fRec10[1] + fRec11[1] * fSlow34));
			fRec12[0] = fRec12[1] + fRec13[1];
			fRec13[0] = fRec13[1] + fSlow39 * (0.5f * fTemp6 * fSlow40 - (fRec12[1] + fRec13[1] * fSlow41));
			fRec14[0] = fRec14[1] + fRec15[1];
			fRec15[0] = fRec15[1] + fSlow46 * (0.5f * fTemp6 * fSlow47 - (fRec14[1] + fRec15[1] * fSlow48));
			output0[i0] = static_cast<FAUSTFLOAT>(fSlow3 * (fRec1[0] + fRec9[0] + fRec11[0] + fRec13[0] + fRec15[0]));
			fRec0[1] = fRec0[0];
			iRec4[1] = iRec4[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fVec0[1] = fVec0[0];
			fRec7[1] = fRec7[0];
			fVec1[1] = fVec1[0];
			fRec1[1] = fRec1[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
			fRec13[1] = fRec13[0];
			fRec14[1] = fRec14[0];
			fRec15[1] = fRec15[0];
		}
	}

};

#endif
