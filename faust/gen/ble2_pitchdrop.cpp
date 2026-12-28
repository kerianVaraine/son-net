/* ------------------------------------------------------------
author: "son-net spike"
name: "ble2_pitchdrop"
version: "0.1"
Code generated with Faust 2.95.5 (https://faust.grame.fr)
Compilation options: -lang cpp -fpga-mem-th 4 -ct 1 -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0
------------------------------------------------------------ */

#ifndef  __mydsp_H__
#define  __mydsp_H__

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

static float mydsp_faustpower2_f(float value_f) {
	return value_f * value_f;
}

class mydsp : public dsp {
	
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
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fHslider5;
	float fVec0[2];
	float fConst3;
	float fRec2[2];
	float fConst4;
	float fConst5;
	FAUSTFLOAT fHslider6;
	int iRec5[2];
	float fConst6;
	float fConst7;
	float fConst8;
	float fConst9;
	float fConst10;
	float fRec6[2];
	float fConst11;
	float fRec7[2];
	float fRec3[2];
	float fRec4[2];
	float fConst12;
	float fRec8[2];
	float fVec1[2];
	float fRec1[2];
	float fRec9[2];
	float fRec10[2];
	float fRec11[2];
	float fRec12[2];
	float fRec13[2];
	float fRec14[2];
	float fRec15[2];
	float fRec16[2];
	
 public:
	mydsp() {
	}
	
	mydsp(const mydsp&) = default;
	
	virtual ~mydsp() = default;
	
	mydsp& operator=(const mydsp&) = default;
	
	void metadata(Meta* m) { 
		m->declare("author", "son-net spike");
		m->declare("compile_options", "-lang cpp -fpga-mem-th 4 -ct 1 -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0");
		m->declare("description", "BLE bar variant: ble_bar2 modal bank (marimba / vibraphone / metal, same tables and gate-edge noise-burst exciter) plus a strike pitch envelope. Every gate rising edge restarts the modes `pitchDrop` semitones sharp (bend = 2^(pitchDrop*env/12), env T60 = 80 ms) and the pitch settles to `freq`. At pitchDrop = 0 the output is sample-identical to ble_bar2.");
		m->declare("filename", "ble2_pitchdrop.dsp");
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
		m->declare("name", "ble2_pitchdrop");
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
		fConst1 = 3.4538777f / fConst0;
		fConst2 = 3.1415927f / fConst0;
		fConst3 = std::exp(-(86.3475f / fConst0));
		fConst4 = 0.45f * fConst0;
		fConst5 = 11025.0f / fConst0;
		fConst6 = std::tan(std::max<float>(0.0f, std::min<float>(125.663704f / fConst0, 1.5676547f)));
		fConst7 = -1.4142135f - fConst6;
		fConst8 = fConst6 + 1.4142135f;
		fConst9 = fConst6 * std::min<float>(3.4028235e+38f, 1.0f / (fConst6 * fConst8 + 1.0f));
		fConst10 = 2.0f * fConst9;
		fConst11 = 2.0f * fConst6;
		fConst12 = std::exp(-(1151.3f / fConst0));
	}
	
	virtual void instanceResetUserInterface() {
		fHslider0 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider1 = static_cast<FAUSTFLOAT>(0.8f);
		fHslider2 = static_cast<FAUSTFLOAT>(0.9f);
		fHslider3 = static_cast<FAUSTFLOAT>(3.3e+02f);
		fHslider4 = static_cast<FAUSTFLOAT>(4.0f);
		fHslider5 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider6 = static_cast<FAUSTFLOAT>(0.6f);
	}
	
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = faust_wrap_add(l0, 1)) {
			fRec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = faust_wrap_add(l1, 1)) {
			fVec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = faust_wrap_add(l2, 1)) {
			fRec2[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = faust_wrap_add(l3, 1)) {
			iRec5[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = faust_wrap_add(l4, 1)) {
			fRec6[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = faust_wrap_add(l5, 1)) {
			fRec7[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = faust_wrap_add(l6, 1)) {
			fRec3[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = faust_wrap_add(l7, 1)) {
			fRec4[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = faust_wrap_add(l8, 1)) {
			fRec8[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = faust_wrap_add(l9, 1)) {
			fVec1[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = faust_wrap_add(l10, 1)) {
			fRec1[l10] = 0.0f;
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
		for (int l18 = 0; l18 < 2; l18 = faust_wrap_add(l18, 1)) {
			fRec16[l18] = 0.0f;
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
		ui_interface->openVerticalBox("ble2_pitchdrop");
		ui_interface->addHorizontalSlider("brightness", &fHslider6, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("decay", &fHslider2, FAUSTFLOAT(0.9f), FAUSTFLOAT(0.05f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider3, "unit", "Hz");
		ui_interface->addHorizontalSlider("freq", &fHslider3, FAUSTFLOAT(3.3e+02f), FAUSTFLOAT(8e+01f), FAUSTFLOAT(1.2e+03f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider1, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("gate", &fHslider5, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("material", &fHslider0, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider4, "unit", "st");
		ui_interface->addHorizontalSlider("pitchDrop", &fHslider4, FAUSTFLOAT(4.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.01f));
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
		float fSlow6 = mydsp_faustpower2_f(fSlow5);
		float fSlow7 = 1.0f - fSlow6;
		float fSlow8 = static_cast<float>(fHslider3);
		float fSlow9 = 0.083333336f * static_cast<float>(fHslider4);
		float fSlow10 = static_cast<float>(fHslider5);
		float fSlow11 = mydsp_faustpower2_f(fSlow5 + 1.0f);
		float fSlow12 = static_cast<float>(fHslider6);
		float fSlow13 = mydsp_faustpower2_f(fSlow12);
		float fSlow14 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * (static_cast<float>(((iSlow1) ? 600 : ((iSlow2) ? 400 : 1000))) + fSlow13 * static_cast<float>(((iSlow1) ? 9000 : ((iSlow2) ? 5000 : 12000)))), 1.5676547f)));
		float fSlow15 = fSlow14 + 1.4142135f;
		float fSlow16 = fSlow14 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow14 * fSlow15 + 1.0f));
		float fSlow17 = 2.0f * fSlow16;
		float fSlow18 = 2.0f * fSlow14;
		float fSlow19 = tanhf(fConst1 / std::max<float>(fSlow4 * ((iSlow1) ? 0.65f : 0.85f), 0.01f));
		float fSlow20 = mydsp_faustpower2_f(fSlow19);
		float fSlow21 = 1.0f - fSlow20;
		float fSlow22 = fSlow8 * ((iSlow1) ? 3.99f : ((iSlow2) ? 4.0f : 2.756f));
		float fSlow23 = mydsp_faustpower2_f(fSlow19 + 1.0f);
		float fSlow24 = fConst5 * fSlow12 * ((iSlow1) ? 0.42f : ((iSlow2) ? 0.3f : 0.5f));
		float fSlow25 = tanhf(fConst1 / std::max<float>(fSlow4 * ((iSlow1) ? 0.42f : ((iSlow2) ? 0.65f : 0.7f)), 0.01f));
		float fSlow26 = mydsp_faustpower2_f(fSlow25);
		float fSlow27 = 1.0f - fSlow26;
		float fSlow28 = fSlow8 * ((iSlow1) ? 10.15f : ((iSlow2) ? 1e+01f : 5.404f));
		float fSlow29 = mydsp_faustpower2_f(fSlow25 + 1.0f);
		float fSlow30 = fConst5 * ((iSlow1) ? 0.2f : ((iSlow2) ? 0.12f : 0.3f)) * std::pow(fSlow12, 1.5f);
		float fSlow31 = tanhf(fConst1 / std::max<float>(fSlow4 * ((iSlow1) ? 0.28f : ((iSlow2) ? 0.5f : 0.55f)), 0.01f));
		float fSlow32 = mydsp_faustpower2_f(fSlow31);
		float fSlow33 = 1.0f - fSlow32;
		float fSlow34 = fSlow8 * ((iSlow1) ? 18.2f : ((iSlow2) ? 18.2f : 8.933f));
		float fSlow35 = mydsp_faustpower2_f(fSlow31 + 1.0f);
		float fSlow36 = fConst5 * ((iSlow1) ? 0.09f : ((iSlow2) ? 0.05f : 0.18f)) * fSlow13;
		float fSlow37 = tanhf(fConst1 / std::max<float>(fSlow4 * ((iSlow1) ? 0.18f : ((iSlow2) ? 0.4f : 0.45f)), 0.01f));
		float fSlow38 = mydsp_faustpower2_f(fSlow37);
		float fSlow39 = 1.0f - fSlow38;
		float fSlow40 = fSlow8 * ((iSlow1) ? 29.6f : ((iSlow2) ? 29.6f : 13.344f));
		float fSlow41 = mydsp_faustpower2_f(fSlow37 + 1.0f);
		float fSlow42 = fConst5 * ((iSlow1) ? 0.04f : ((iSlow2) ? 0.02f : 0.1f)) * std::pow(fSlow12, 2.5f);
		for (int i0 = 0; i0 < count; i0 = faust_wrap_add(i0, 1)) {
			fRec0[0] = fRec0[1] + fRec1[1];
			fVec0[0] = fSlow10;
			float fTemp0 = static_cast<float>(fSlow10 > fVec0[1]);
			fRec2[0] = fTemp0 + fConst3 * fRec2[1];
			float fTemp1 = std::pow(2.0f, fSlow9 * fRec2[0]);
			float fTemp2 = fSlow6 + fSlow7 * mydsp_faustpower2_f(std::sin(fConst2 * std::min<float>(fSlow8 * fTemp1, fConst4)));
			iRec5[0] = faust_wrap_add(12345, faust_wrap_mul(1103515245, iRec5[1]));
			float fTemp3 = 4.656613e-10f * static_cast<float>(iRec5[0]);
			float fTemp4 = fTemp3 - (fConst8 * fRec6[1] + fRec7[1]);
			fRec6[0] = fRec6[1] + fConst10 * fTemp4;
			float fTemp5 = fRec6[1] + fConst9 * fTemp4;
			fRec7[0] = fRec7[1] + fConst11 * fTemp5;
			float fTemp6 = fTemp3 + fConst7 * fTemp5 - (fRec7[1] + fSlow15 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fSlow17 * fTemp6;
			float fTemp7 = fRec3[1] + fSlow16 * fTemp6;
			fRec4[0] = fRec4[1] + fSlow18 * fTemp7;
			fRec8[0] = fTemp0 + fConst12 * fRec8[1];
			float fTemp8 = (fRec4[1] + fSlow14 * fTemp7) * fRec8[0];
			fVec1[0] = fTemp8;
			float fTemp9 = fTemp8 + fVec1[1];
			fRec1[0] = fRec1[1] + std::min<float>(4.0f * (fTemp2 / fSlow11), 3.4028235e+38f) * (0.5f * std::min<float>(fConst5 * (fSlow11 / fTemp2), 3.4028235e+38f) * fTemp9 - (fRec0[1] + fRec1[1] * (1.0f + std::min<float>(fSlow5 / fTemp2, 3.4028235e+38f))));
			fRec9[0] = fRec9[1] + fRec10[1];
			float fTemp10 = fSlow20 + fSlow21 * mydsp_faustpower2_f(std::sin(fConst2 * std::min<float>(fSlow22 * fTemp1, fConst4)));
			fRec10[0] = fRec10[1] + std::min<float>(4.0f * (fTemp10 / fSlow23), 3.4028235e+38f) * (0.5f * fTemp9 * std::min<float>(fSlow24 * (fSlow23 / fTemp10), 3.4028235e+38f) - (fRec9[1] + fRec10[1] * (1.0f + std::min<float>(fSlow19 / fTemp10, 3.4028235e+38f))));
			fRec11[0] = fRec11[1] + fRec12[1];
			float fTemp11 = fSlow26 + fSlow27 * mydsp_faustpower2_f(std::sin(fConst2 * std::min<float>(fSlow28 * fTemp1, fConst4)));
			fRec12[0] = fRec12[1] + std::min<float>(4.0f * (fTemp11 / fSlow29), 3.4028235e+38f) * (0.5f * fTemp9 * std::min<float>(fSlow30 * (fSlow29 / fTemp11), 3.4028235e+38f) - (fRec11[1] + fRec12[1] * (1.0f + std::min<float>(fSlow25 / fTemp11, 3.4028235e+38f))));
			fRec13[0] = fRec13[1] + fRec14[1];
			float fTemp12 = fSlow32 + fSlow33 * mydsp_faustpower2_f(std::sin(fConst2 * std::min<float>(fSlow34 * fTemp1, fConst4)));
			fRec14[0] = fRec14[1] + std::min<float>(4.0f * (fTemp12 / fSlow35), 3.4028235e+38f) * (0.5f * fTemp9 * std::min<float>(fSlow36 * (fSlow35 / fTemp12), 3.4028235e+38f) - (fRec13[1] + fRec14[1] * (1.0f + std::min<float>(fSlow31 / fTemp12, 3.4028235e+38f))));
			fRec15[0] = fRec15[1] + fRec16[1];
			float fTemp13 = fSlow38 + fSlow39 * mydsp_faustpower2_f(std::sin(fConst2 * std::min<float>(fSlow40 * fTemp1, fConst4)));
			fRec16[0] = fRec16[1] + std::min<float>(4.0f * (fTemp13 / fSlow41), 3.4028235e+38f) * (0.5f * fTemp9 * std::min<float>(fSlow42 * (fSlow41 / fTemp13), 3.4028235e+38f) - (fRec15[1] + fRec16[1] * (1.0f + std::min<float>(fSlow37 / fTemp13, 3.4028235e+38f))));
			output0[i0] = static_cast<FAUSTFLOAT>(fSlow3 * (fRec1[0] + fRec10[0] + fRec12[0] + fRec14[0] + fRec16[0]));
			fRec0[1] = fRec0[0];
			fVec0[1] = fVec0[0];
			fRec2[1] = fRec2[0];
			iRec5[1] = iRec5[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec8[1] = fRec8[0];
			fVec1[1] = fVec1[0];
			fRec1[1] = fRec1[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
			fRec13[1] = fRec13[0];
			fRec14[1] = fRec14[0];
			fRec15[1] = fRec15[0];
			fRec16[1] = fRec16[0];
		}
	}

};

#endif
