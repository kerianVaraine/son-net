/* ------------------------------------------------------------
author: "son-net spike"
name: "cell2_membrane_seq"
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
	
	float fRec0[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	FAUSTFLOAT fHslider0;
	float fConst2;
	float fConst3;
	int iRec2[2];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst4;
	float fConst5;
	FAUSTFLOAT fHslider3;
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
	int iVec0[2];
	float fRec8[2];
	float fVec1[2];
	float fRec1[2];
	float fRec9[2];
	float fConst13;
	float fRec10[2];
	float fRec11[2];
	float fConst14;
	float fRec12[2];
	float fRec13[2];
	float fConst15;
	float fRec14[2];
	float fRec15[2];
	float fConst16;
	float fRec16[2];
	float fRec17[2];
	float fConst17;
	float fRec18[2];
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fHslider5;
	
 public:
	mydsp() {
	}
	
	mydsp(const mydsp&) = default;
	
	virtual ~mydsp() = default;
	
	mydsp& operator=(const mydsp&) = default;
	
	void metadata(Meta* m) { 
		m->declare("author", "son-net spike");
		m->declare("basics.lib/name", "Faust Basic Element Library");
		m->declare("basics.lib/version", "1.23.10");
		m->declare("compile_options", "-lang cpp -fpga-mem-th 4 -ct 1 -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0");
		m->declare("description", "Desktop tower-scenario membrane sequence: same 6-mode clamped circular-membrane bank (Bessel-zero ratios 1/1.593/2.136/2.295/2.653/2.917) and gate-edge noise-burst exciter as cell_membrane.dsp, with an internal 20 s sparse strike schedule: 0.8 / 4.3 / 7.8 s at freqA (tower A, raw strength 0.25) then 11.3 / 14.8 / 18.3 s at freqB (tower B, raw strength 0.6; tower change at 11 s), 3.5 s spacing, 20 ms gate pulses, decay 2.5 s T60, brightness 0.6. gainA/gainB are the effective membrane output scalings at the new cell staging levels: strength01=((rssi+120)/60)^0.6, L=clamp(strength01*1.3,0,1), voice velocity=L, trim=1.3, effective gain=0.8*L*1.3 -> 0.58849 at raw 0.25 and 0.99510 at raw 0.60. Strike offsets chosen so the six noise-burst realisations are representative (per-strike peak 0.18-0.50, max 0.50); see NOTES-cell.md (membrane noise-realisation spread).");
		m->declare("filename", "cell2_membrane_seq.dsp");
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
		m->declare("name", "cell2_membrane_seq");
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
		fConst3 = 1.0f / fConst0;
		fConst4 = 0.45f * fConst0;
		fConst5 = 11025.0f / fConst0;
		fConst6 = std::tan(std::max<float>(0.0f, std::min<float>(78.53982f / fConst0, 1.5676547f)));
		fConst7 = -1.4142135f - fConst6;
		fConst8 = fConst6 + 1.4142135f;
		fConst9 = fConst6 * std::min<float>(3.4028235e+38f, 1.0f / (fConst6 * fConst8 + 1.0f));
		fConst10 = 2.0f * fConst9;
		fConst11 = 2.0f * fConst6;
		fConst12 = std::exp(-(690.78f / fConst0));
		fConst13 = 6063.75f / fConst0;
		fConst14 = 4189.5f / fConst0;
		fConst15 = 3307.5f / fConst0;
		fConst16 = 2205.0f / fConst0;
		fConst17 = 1433.25f / fConst0;
	}
	
	virtual void instanceResetUserInterface() {
		fHslider0 = static_cast<FAUSTFLOAT>(2.5f);
		fHslider1 = static_cast<FAUSTFLOAT>(147.0f);
		fHslider2 = static_cast<FAUSTFLOAT>(196.0f);
		fHslider3 = static_cast<FAUSTFLOAT>(0.6f);
		fHslider4 = static_cast<FAUSTFLOAT>(0.58849f);
		fHslider5 = static_cast<FAUSTFLOAT>(0.9951f);
	}
	
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = faust_wrap_add(l0, 1)) {
			fRec0[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = faust_wrap_add(l1, 1)) {
			iRec2[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = faust_wrap_add(l2, 1)) {
			iRec5[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = faust_wrap_add(l3, 1)) {
			fRec6[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = faust_wrap_add(l4, 1)) {
			fRec7[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = faust_wrap_add(l5, 1)) {
			fRec3[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = faust_wrap_add(l6, 1)) {
			fRec4[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = faust_wrap_add(l7, 1)) {
			iVec0[l7] = 0;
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
		for (int l19 = 0; l19 < 2; l19 = faust_wrap_add(l19, 1)) {
			fRec17[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = faust_wrap_add(l20, 1)) {
			fRec18[l20] = 0.0f;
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
		ui_interface->openVerticalBox("cell2_membrane_seq");
		ui_interface->addHorizontalSlider("brightness", &fHslider3, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "unit", "s");
		ui_interface->addHorizontalSlider("decay", &fHslider0, FAUSTFLOAT(2.5f), FAUSTFLOAT(0.1f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("freqA", &fHslider1, FAUSTFLOAT(147.0f), FAUSTFLOAT(55.0f), FAUSTFLOAT(2.4e+02f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("freqB", &fHslider2, FAUSTFLOAT(196.0f), FAUSTFLOAT(55.0f), FAUSTFLOAT(2.4e+02f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gainA", &fHslider4, FAUSTFLOAT(0.58849f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1e-05f));
		ui_interface->addHorizontalSlider("gainB", &fHslider5, FAUSTFLOAT(0.9951f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1e-05f));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = static_cast<float>(fHslider0);
		float fSlow1 = tanhf(fConst1 / std::max<float>(fSlow0, 0.01f));
		float fSlow2 = mydsp_faustpower2_f(fSlow1);
		float fSlow3 = 1.0f - fSlow2;
		float fSlow4 = static_cast<float>(fHslider1);
		float fSlow5 = static_cast<float>(fHslider2);
		float fSlow6 = mydsp_faustpower2_f(fSlow1 + 1.0f);
		float fSlow7 = static_cast<float>(fHslider3);
		float fSlow8 = mydsp_faustpower2_f(fSlow7);
		float fSlow9 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * (4e+03f * fSlow8 + 4e+02f), 1.5676547f)));
		float fSlow10 = fSlow9 + 1.4142135f;
		float fSlow11 = fSlow9 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow9 * fSlow10 + 1.0f));
		float fSlow12 = 2.0f * fSlow11;
		float fSlow13 = 2.0f * fSlow9;
		float fSlow14 = tanhf(fConst1 / std::max<float>(0.8f * fSlow0, 0.01f));
		float fSlow15 = mydsp_faustpower2_f(fSlow14);
		float fSlow16 = 1.0f - fSlow15;
		float fSlow17 = mydsp_faustpower2_f(fSlow14 + 1.0f);
		float fSlow18 = fConst13 * fSlow7;
		float fSlow19 = tanhf(fConst1 / std::max<float>(0.65f * fSlow0, 0.01f));
		float fSlow20 = mydsp_faustpower2_f(fSlow19);
		float fSlow21 = 1.0f - fSlow20;
		float fSlow22 = mydsp_faustpower2_f(fSlow19 + 1.0f);
		float fSlow23 = fConst14 * std::pow(fSlow7, 1.5f);
		float fSlow24 = tanhf(fConst1 / std::max<float>(0.55f * fSlow0, 0.01f));
		float fSlow25 = mydsp_faustpower2_f(fSlow24);
		float fSlow26 = 1.0f - fSlow25;
		float fSlow27 = mydsp_faustpower2_f(fSlow24 + 1.0f);
		float fSlow28 = fConst15 * fSlow8;
		float fSlow29 = tanhf(fConst1 / std::max<float>(0.45f * fSlow0, 0.01f));
		float fSlow30 = mydsp_faustpower2_f(fSlow29);
		float fSlow31 = 1.0f - fSlow30;
		float fSlow32 = mydsp_faustpower2_f(fSlow29 + 1.0f);
		float fSlow33 = std::pow(fSlow7, 2.5f);
		float fSlow34 = fConst16 * fSlow33;
		float fSlow35 = tanhf(fConst1 / std::max<float>(0.38f * fSlow0, 0.01f));
		float fSlow36 = mydsp_faustpower2_f(fSlow35);
		float fSlow37 = 1.0f - fSlow36;
		float fSlow38 = mydsp_faustpower2_f(fSlow35 + 1.0f);
		float fSlow39 = fConst17 * fSlow33;
		float fSlow40 = static_cast<float>(fHslider4);
		float fSlow41 = static_cast<float>(fHslider5);
		for (int i0 = 0; i0 < count; i0 = faust_wrap_add(i0, 1)) {
			fRec0[0] = fRec0[1] + fRec1[1];
			iRec2[0] = faust_wrap_add(1, iRec2[1]);
			float fTemp0 = fConst3 * static_cast<float>(iRec2[1]);
			int iTemp1 = fTemp0 >= 11.0f;
			float fTemp2 = ((iTemp1) ? fSlow5 : fSlow4);
			float fTemp3 = fSlow2 + fSlow3 * mydsp_faustpower2_f(std::sin(fConst2 * std::min<float>(fTemp2, fConst4)));
			iRec5[0] = faust_wrap_add(12345, faust_wrap_mul(1103515245, iRec5[1]));
			float fTemp4 = 4.656613e-10f * static_cast<float>(iRec5[0]);
			float fTemp5 = fTemp4 - (fConst8 * fRec6[1] + fRec7[1]);
			fRec6[0] = fRec6[1] + fConst10 * fTemp5;
			float fTemp6 = fRec6[1] + fConst9 * fTemp5;
			fRec7[0] = fRec7[1] + fConst11 * fTemp6;
			float fTemp7 = fTemp4 + fConst7 * fTemp6 - (fRec7[1] + fSlow10 * fRec3[1] + fRec4[1]);
			fRec3[0] = fRec3[1] + fSlow12 * fTemp7;
			float fTemp8 = fRec3[1] + fSlow11 * fTemp7;
			fRec4[0] = fRec4[1] + fSlow13 * fTemp8;
			int iTemp9 = faust_wrap_add(faust_wrap_add(faust_wrap_add(faust_wrap_add(faust_wrap_add((fTemp0 >= 0.8f) * (fTemp0 < 0.82f), (fTemp0 >= 4.3f) * (fTemp0 < 4.32f)), (fTemp0 >= 7.8f) * (fTemp0 < 7.82f)), (fTemp0 >= 11.3f) * (fTemp0 < 11.32f)), (fTemp0 >= 14.8f) * (fTemp0 < 14.82f)), (fTemp0 >= 18.3f) * (fTemp0 < 18.32f));
			iVec0[0] = iTemp9;
			fRec8[0] = fConst12 * fRec8[1] + static_cast<float>(iTemp9 > iVec0[1]);
			float fTemp10 = (fRec4[1] + fSlow9 * fTemp8) * fRec8[0];
			fVec1[0] = fTemp10;
			float fTemp11 = fTemp10 + fVec1[1];
			fRec1[0] = fRec1[1] + std::min<float>(4.0f * (fTemp3 / fSlow6), 3.4028235e+38f) * (0.5f * std::min<float>(fConst5 * (fSlow6 / fTemp3), 3.4028235e+38f) * fTemp11 - (fRec0[1] + fRec1[1] * (1.0f + std::min<float>(fSlow1 / fTemp3, 3.4028235e+38f))));
			fRec9[0] = fRec9[1] + fRec10[1];
			float fTemp12 = fSlow15 + fSlow16 * mydsp_faustpower2_f(std::sin(fConst2 * std::min<float>(1.593f * fTemp2, fConst4)));
			fRec10[0] = fRec10[1] + std::min<float>(4.0f * (fTemp12 / fSlow17), 3.4028235e+38f) * (0.5f * fTemp11 * std::min<float>(fSlow18 * (fSlow17 / fTemp12), 3.4028235e+38f) - (fRec9[1] + fRec10[1] * (1.0f + std::min<float>(fSlow14 / fTemp12, 3.4028235e+38f))));
			fRec11[0] = fRec11[1] + fRec12[1];
			float fTemp13 = fSlow20 + fSlow21 * mydsp_faustpower2_f(std::sin(fConst2 * std::min<float>(2.136f * fTemp2, fConst4)));
			fRec12[0] = fRec12[1] + std::min<float>(4.0f * (fTemp13 / fSlow22), 3.4028235e+38f) * (0.5f * fTemp11 * std::min<float>(fSlow23 * (fSlow22 / fTemp13), 3.4028235e+38f) - (fRec11[1] + fRec12[1] * (1.0f + std::min<float>(fSlow19 / fTemp13, 3.4028235e+38f))));
			fRec13[0] = fRec13[1] + fRec14[1];
			float fTemp14 = fSlow25 + fSlow26 * mydsp_faustpower2_f(std::sin(fConst2 * std::min<float>(2.295f * fTemp2, fConst4)));
			fRec14[0] = fRec14[1] + std::min<float>(4.0f * (fTemp14 / fSlow27), 3.4028235e+38f) * (0.5f * fTemp11 * std::min<float>(fSlow28 * (fSlow27 / fTemp14), 3.4028235e+38f) - (fRec13[1] + fRec14[1] * (1.0f + std::min<float>(fSlow24 / fTemp14, 3.4028235e+38f))));
			fRec15[0] = fRec15[1] + fRec16[1];
			float fTemp15 = fSlow30 + fSlow31 * mydsp_faustpower2_f(std::sin(fConst2 * std::min<float>(2.653f * fTemp2, fConst4)));
			fRec16[0] = fRec16[1] + std::min<float>(4.0f * (fTemp15 / fSlow32), 3.4028235e+38f) * (0.5f * fTemp11 * std::min<float>(fSlow34 * (fSlow32 / fTemp15), 3.4028235e+38f) - (fRec15[1] + fRec16[1] * (1.0f + std::min<float>(fSlow29 / fTemp15, 3.4028235e+38f))));
			fRec17[0] = fRec17[1] + fRec18[1];
			float fTemp16 = fSlow36 + fSlow37 * mydsp_faustpower2_f(std::sin(fConst2 * std::min<float>(2.917f * fTemp2, fConst4)));
			fRec18[0] = fRec18[1] + std::min<float>(4.0f * (fTemp16 / fSlow38), 3.4028235e+38f) * (0.5f * fTemp11 * std::min<float>(fSlow39 * (fSlow38 / fTemp16), 3.4028235e+38f) - (fRec17[1] + fRec18[1] * (1.0f + std::min<float>(fSlow35 / fTemp16, 3.4028235e+38f))));
			output0[i0] = static_cast<FAUSTFLOAT>(0.13f * (fRec1[0] + fRec10[0] + fRec12[0] + fRec14[0] + fRec16[0] + fRec18[0]) * ((iTemp1) ? fSlow41 : fSlow40));
			fRec0[1] = fRec0[0];
			iRec2[1] = iRec2[0];
			iRec5[1] = iRec5[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			iVec0[1] = iVec0[0];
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
			fRec17[1] = fRec17[0];
			fRec18[1] = fRec18[0];
		}
	}

};

#endif
