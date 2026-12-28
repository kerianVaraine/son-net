/* ------------------------------------------------------------
author: "son-net spike"
name: "classic2_reso"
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
	int fSampleRate;
	float fConst0;
	float fConst1;
	FAUSTFLOAT fHslider1;
	float fConst2;
	float fRec2[2];
	float fConst3;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fHslider5;
	float fVec0[2];
	float fConst4;
	float fRec4[2];
	float fConst5;
	FAUSTFLOAT fHslider6;
	int iRec7[2];
	float fConst6;
	float fConst7;
	float fConst8;
	float fConst9;
	float fConst10;
	float fRec8[2];
	float fConst11;
	float fRec9[2];
	float fRec5[2];
	float fRec6[2];
	float fConst12;
	float fRec10[2];
	float fVec1[2];
	float fRec3[2];
	float fRec11[2];
	float fConst13;
	float fRec12[2];
	float fRec13[2];
	float fConst14;
	float fRec14[2];
	float fRec15[2];
	float fConst15;
	float fRec16[2];
	float fRec17[2];
	float fConst16;
	float fRec18[2];
	int iConst17;
	float fConst18;
	int iRec19[2];
	float fRec0[2];
	float fRec1[2];
	
 public:
	mydsp() {
	}
	
	mydsp(const mydsp&) = default;
	
	virtual ~mydsp() = default;
	
	mydsp& operator=(const mydsp&) = default;
	
	void metadata(Meta* m) { 
		m->declare("author", "son-net spike");
		m->declare("compile_options", "-lang cpp -fpga-mem-th 4 -ct 1 -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0");
		m->declare("description", "Resonant Classic ping: struck free-free beam / metal modal bank (ratios 1 : 2.756 : 5.404 : 8.933 : 13.344, decayMul 1.6) with longer-ringing upper partials (T60 factors 1.00/0.95/0.90/0.85/0.80 vs classic_ping 1.00/0.85/0.70/0.55/0.45) and richer upper base gains (1.00/0.55/0.34/0.20/0.12), 2nd-order post lowpass lp default 900 Hz, 12 ms raised-cosine attack, plus a slight strike pitch droop control (droop 0..1: modes start up to 1.2 % sharp and relax to nominal, T60 0.15 s). Gain 0.6.");
		m->declare("filename", "classic2_reso.dsp");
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
		m->declare("name", "classic2_reso");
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
		fConst1 = 3.1415927f / fConst0;
		fConst2 = 0.45f * fConst0;
		fConst3 = 3.4538777f / fConst0;
		fConst4 = std::exp(-(46.052f / fConst0));
		fConst5 = 11025.0f / fConst0;
		fConst6 = std::tan(std::max<float>(0.0f, std::min<float>(125.663704f / fConst0, 1.5676547f)));
		fConst7 = -1.4142135f - fConst6;
		fConst8 = fConst6 + 1.4142135f;
		fConst9 = fConst6 * std::min<float>(3.4028235e+38f, 1.0f / (fConst6 * fConst8 + 1.0f));
		fConst10 = 2.0f * fConst9;
		fConst11 = 2.0f * fConst6;
		fConst12 = std::exp(-(1151.3f / fConst0));
		fConst13 = 6063.75f / fConst0;
		fConst14 = 3748.5f / fConst0;
		fConst15 = 2205.0f / fConst0;
		fConst16 = 1323.0f / fConst0;
		iConst17 = std::max<int>(1, static_cast<int>(0.012f * fConst0));
		fConst18 = 3.1415927f / static_cast<float>(iConst17);
	}
	
	virtual void instanceResetUserInterface() {
		fHslider0 = static_cast<FAUSTFLOAT>(0.6f);
		fHslider1 = static_cast<FAUSTFLOAT>(9e+02f);
		fHslider2 = static_cast<FAUSTFLOAT>(0.9f);
		fHslider3 = static_cast<FAUSTFLOAT>(262.0f);
		fHslider4 = static_cast<FAUSTFLOAT>(0.3f);
		fHslider5 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider6 = static_cast<FAUSTFLOAT>(0.6f);
	}
	
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = faust_wrap_add(l0, 1)) {
			fRec2[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = faust_wrap_add(l1, 1)) {
			fVec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = faust_wrap_add(l2, 1)) {
			fRec4[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = faust_wrap_add(l3, 1)) {
			iRec7[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = faust_wrap_add(l4, 1)) {
			fRec8[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = faust_wrap_add(l5, 1)) {
			fRec9[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = faust_wrap_add(l6, 1)) {
			fRec5[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = faust_wrap_add(l7, 1)) {
			fRec6[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = faust_wrap_add(l8, 1)) {
			fRec10[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = faust_wrap_add(l9, 1)) {
			fVec1[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = faust_wrap_add(l10, 1)) {
			fRec3[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = faust_wrap_add(l11, 1)) {
			fRec11[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = faust_wrap_add(l12, 1)) {
			fRec12[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = faust_wrap_add(l13, 1)) {
			fRec13[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = faust_wrap_add(l14, 1)) {
			fRec14[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = faust_wrap_add(l15, 1)) {
			fRec15[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = faust_wrap_add(l16, 1)) {
			fRec16[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = faust_wrap_add(l17, 1)) {
			fRec17[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = faust_wrap_add(l18, 1)) {
			fRec18[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = faust_wrap_add(l19, 1)) {
			iRec19[l19] = 0;
		}
		for (int l20 = 0; l20 < 2; l20 = faust_wrap_add(l20, 1)) {
			fRec0[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = faust_wrap_add(l21, 1)) {
			fRec1[l21] = 0.0f;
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
		ui_interface->openVerticalBox("classic2_reso");
		ui_interface->addHorizontalSlider("brightness", &fHslider6, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("decay", &fHslider2, FAUSTFLOAT(0.9f), FAUSTFLOAT(0.05f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("droop", &fHslider4, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider3, "unit", "Hz");
		ui_interface->addHorizontalSlider("freq", &fHslider3, FAUSTFLOAT(262.0f), FAUSTFLOAT(8e+01f), FAUSTFLOAT(1.2e+03f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider0, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("gate", &fHslider5, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("lp", &fHslider1, FAUSTFLOAT(9e+02f), FAUSTFLOAT(2e+02f), FAUSTFLOAT(5e+03f), FAUSTFLOAT(1.0f));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = static_cast<float>(fHslider0);
		float fSlow1 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * std::min<float>(static_cast<float>(fHslider1), fConst2), 1.5676547f)));
		float fSlow2 = fSlow1 + 1.4142135f;
		float fSlow3 = fSlow1 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow1 * fSlow2 + 1.0f));
		float fSlow4 = 2.0f * fSlow3;
		float fSlow5 = static_cast<float>(fHslider2);
		float fSlow6 = tanhf(fConst3 / std::max<float>(1.6f * fSlow5, 0.01f));
		float fSlow7 = mydsp_faustpower2_f(fSlow6);
		float fSlow8 = 1.0f - fSlow7;
		float fSlow9 = static_cast<float>(fHslider3);
		float fSlow10 = 0.012f * static_cast<float>(fHslider4);
		float fSlow11 = static_cast<float>(fHslider5);
		float fSlow12 = mydsp_faustpower2_f(fSlow6 + 1.0f);
		float fSlow13 = static_cast<float>(fHslider6);
		float fSlow14 = mydsp_faustpower2_f(fSlow13);
		float fSlow15 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * (1.2e+04f * fSlow14 + 1e+03f), 1.5676547f)));
		float fSlow16 = fSlow15 + 1.4142135f;
		float fSlow17 = fSlow15 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow15 * fSlow16 + 1.0f));
		float fSlow18 = 2.0f * fSlow17;
		float fSlow19 = 2.0f * fSlow15;
		float fSlow20 = tanhf(fConst3 / std::max<float>(1.52f * fSlow5, 0.01f));
		float fSlow21 = mydsp_faustpower2_f(fSlow20);
		float fSlow22 = 1.0f - fSlow21;
		float fSlow23 = 2.756f * fSlow9;
		float fSlow24 = mydsp_faustpower2_f(fSlow20 + 1.0f);
		float fSlow25 = fConst13 * fSlow13;
		float fSlow26 = tanhf(fConst3 / std::max<float>(1.44f * fSlow5, 0.01f));
		float fSlow27 = mydsp_faustpower2_f(fSlow26);
		float fSlow28 = 1.0f - fSlow27;
		float fSlow29 = 5.404f * fSlow9;
		float fSlow30 = mydsp_faustpower2_f(fSlow26 + 1.0f);
		float fSlow31 = fConst14 * std::pow(fSlow13, 1.5f);
		float fSlow32 = tanhf(fConst3 / std::max<float>(1.36f * fSlow5, 0.01f));
		float fSlow33 = mydsp_faustpower2_f(fSlow32);
		float fSlow34 = 1.0f - fSlow33;
		float fSlow35 = 8.933f * fSlow9;
		float fSlow36 = mydsp_faustpower2_f(fSlow32 + 1.0f);
		float fSlow37 = fConst15 * fSlow14;
		float fSlow38 = tanhf(fConst3 / std::max<float>(1.28f * fSlow5, 0.01f));
		float fSlow39 = mydsp_faustpower2_f(fSlow38);
		float fSlow40 = 1.0f - fSlow39;
		float fSlow41 = 13.344f * fSlow9;
		float fSlow42 = mydsp_faustpower2_f(fSlow38 + 1.0f);
		float fSlow43 = fConst16 * std::pow(fSlow13, 2.5f);
		float fSlow44 = 2.0f * fSlow1;
		for (int i0 = 0; i0 < count; i0 = faust_wrap_add(i0, 1)) {
			fRec2[0] = fRec2[1] + fRec3[1];
			fVec0[0] = fSlow11;
			int iTemp0 = fSlow11 > fVec0[1];
			float fTemp1 = static_cast<float>(iTemp0);
			fRec4[0] = fTemp1 + fConst4 * fRec4[1];
			float fTemp2 = 1.0f + fSlow10 * fRec4[0];
			float fTemp3 = fSlow7 + fSlow8 * mydsp_faustpower2_f(std::sin(fConst1 * std::min<float>(fSlow9 * fTemp2, fConst2)));
			iRec7[0] = faust_wrap_add(12345, faust_wrap_mul(1103515245, iRec7[1]));
			float fTemp4 = 4.656613e-10f * static_cast<float>(iRec7[0]);
			float fTemp5 = fTemp4 - (fConst8 * fRec8[1] + fRec9[1]);
			fRec8[0] = fRec8[1] + fConst10 * fTemp5;
			float fTemp6 = fRec8[1] + fConst9 * fTemp5;
			fRec9[0] = fRec9[1] + fConst11 * fTemp6;
			float fTemp7 = fTemp4 + fConst7 * fTemp6 - (fRec9[1] + fSlow16 * fRec5[1] + fRec6[1]);
			fRec5[0] = fRec5[1] + fSlow18 * fTemp7;
			float fTemp8 = fRec5[1] + fSlow17 * fTemp7;
			fRec6[0] = fRec6[1] + fSlow19 * fTemp8;
			fRec10[0] = fTemp1 + fConst12 * fRec10[1];
			float fTemp9 = (fRec6[1] + fSlow15 * fTemp8) * fRec10[0];
			fVec1[0] = fTemp9;
			float fTemp10 = fTemp9 + fVec1[1];
			fRec3[0] = fRec3[1] + std::min<float>(4.0f * (fTemp3 / fSlow12), 3.4028235e+38f) * (0.5f * std::min<float>(fConst5 * (fSlow12 / fTemp3), 3.4028235e+38f) * fTemp10 - (fRec2[1] + fRec3[1] * (1.0f + std::min<float>(fSlow6 / fTemp3, 3.4028235e+38f))));
			fRec11[0] = fRec11[1] + fRec12[1];
			float fTemp11 = fSlow21 + fSlow22 * mydsp_faustpower2_f(std::sin(fConst1 * std::min<float>(fSlow23 * fTemp2, fConst2)));
			fRec12[0] = fRec12[1] + std::min<float>(4.0f * (fTemp11 / fSlow24), 3.4028235e+38f) * (0.5f * fTemp10 * std::min<float>(fSlow25 * (fSlow24 / fTemp11), 3.4028235e+38f) - (fRec11[1] + fRec12[1] * (1.0f + std::min<float>(fSlow20 / fTemp11, 3.4028235e+38f))));
			fRec13[0] = fRec13[1] + fRec14[1];
			float fTemp12 = fSlow27 + fSlow28 * mydsp_faustpower2_f(std::sin(fConst1 * std::min<float>(fSlow29 * fTemp2, fConst2)));
			fRec14[0] = fRec14[1] + std::min<float>(4.0f * (fTemp12 / fSlow30), 3.4028235e+38f) * (0.5f * fTemp10 * std::min<float>(fSlow31 * (fSlow30 / fTemp12), 3.4028235e+38f) - (fRec13[1] + fRec14[1] * (1.0f + std::min<float>(fSlow26 / fTemp12, 3.4028235e+38f))));
			fRec15[0] = fRec15[1] + fRec16[1];
			float fTemp13 = fSlow33 + fSlow34 * mydsp_faustpower2_f(std::sin(fConst1 * std::min<float>(fSlow35 * fTemp2, fConst2)));
			fRec16[0] = fRec16[1] + std::min<float>(4.0f * (fTemp13 / fSlow36), 3.4028235e+38f) * (0.5f * fTemp10 * std::min<float>(fSlow37 * (fSlow36 / fTemp13), 3.4028235e+38f) - (fRec15[1] + fRec16[1] * (1.0f + std::min<float>(fSlow32 / fTemp13, 3.4028235e+38f))));
			fRec17[0] = fRec17[1] + fRec18[1];
			float fTemp14 = fSlow39 + fSlow40 * mydsp_faustpower2_f(std::sin(fConst1 * std::min<float>(fSlow41 * fTemp2, fConst2)));
			fRec18[0] = fRec18[1] + std::min<float>(4.0f * (fTemp14 / fSlow42), 3.4028235e+38f) * (0.5f * fTemp10 * std::min<float>(fSlow43 * (fSlow42 / fTemp14), 3.4028235e+38f) - (fRec17[1] + fRec18[1] * (1.0f + std::min<float>(fSlow38 / fTemp14, 3.4028235e+38f))));
			iRec19[0] = faust_wrap_add(1, faust_wrap_mul(iRec19[1], faust_wrap_sub(1, iTemp0)));
			float fTemp15 = 0.10875f * (fRec3[0] + fRec12[0] + fRec14[0] + fRec16[0] + fRec18[0]) * (1.0f - std::cos(fConst18 * static_cast<float>(std::min<int>(faust_wrap_add(-1, iRec19[0]), iConst17)))) - (fSlow2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fSlow4 * fTemp15;
			float fTemp16 = fRec0[1] + fSlow3 * fTemp15;
			fRec1[0] = fRec1[1] + fSlow44 * fTemp16;
			output0[i0] = static_cast<FAUSTFLOAT>(fSlow0 * (fRec1[1] + fSlow1 * fTemp16));
			fRec2[1] = fRec2[0];
			fVec0[1] = fVec0[0];
			fRec4[1] = fRec4[0];
			iRec7[1] = iRec7[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec10[1] = fRec10[0];
			fVec1[1] = fVec1[0];
			fRec3[1] = fRec3[0];
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
			fRec13[1] = fRec13[0];
			fRec14[1] = fRec14[0];
			fRec15[1] = fRec15[0];
			fRec16[1] = fRec16[0];
			fRec17[1] = fRec17[0];
			fRec18[1] = fRec18[0];
			iRec19[1] = iRec19[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}

};

#endif
