/* ------------------------------------------------------------
author: "son-net spike"
name: "classic2_soft"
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
	float fConst4;
	FAUSTFLOAT fHslider4;
	int iRec6[2];
	float fConst5;
	float fConst6;
	float fConst7;
	float fConst8;
	float fConst9;
	float fRec7[2];
	float fConst10;
	float fRec8[2];
	float fRec4[2];
	float fRec5[2];
	FAUSTFLOAT fHslider5;
	float fVec0[2];
	float fConst11;
	float fRec9[2];
	float fVec1[2];
	float fRec3[2];
	float fRec10[2];
	float fConst12;
	float fRec11[2];
	float fRec12[2];
	float fConst13;
	float fRec13[2];
	float fRec14[2];
	float fConst14;
	float fRec15[2];
	float fRec16[2];
	float fConst15;
	float fRec17[2];
	float fRec18[2];
	float fConst16;
	float fRec19[2];
	int iConst17;
	float fConst18;
	int iRec20[2];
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
		m->declare("description", "Maximally unobtrusive Classic ping: struck membrane bank (Bessel-zero ratios 1 : 1.593 : 2.136 : 2.295 : 2.653 : 2.917) in a sine-mode, fundamental-dominant weighting (upper-mode base gains 0.32/0.18/0.12/0.08/0.05), soft 10 ms noise-burst mallet strike, 25 ms raised-cosine output attack, 2nd-order post lowpass (lp default 500 Hz) and conservative gain 0.6. Decay control is the fundamental T60 directly.");
		m->declare("filename", "classic2_soft.dsp");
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
		m->declare("name", "classic2_soft");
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
		fConst4 = 11025.0f / fConst0;
		fConst5 = std::tan(std::max<float>(0.0f, std::min<float>(78.53982f / fConst0, 1.5676547f)));
		fConst6 = -1.4142135f - fConst5;
		fConst7 = fConst5 + 1.4142135f;
		fConst8 = fConst5 * std::min<float>(3.4028235e+38f, 1.0f / (fConst5 * fConst7 + 1.0f));
		fConst9 = 2.0f * fConst8;
		fConst10 = 2.0f * fConst5;
		fConst11 = std::exp(-(690.78f / fConst0));
		fConst12 = 3528.0f / fConst0;
		fConst13 = 1984.5f / fConst0;
		fConst14 = 1323.0f / fConst0;
		fConst15 = 882.0f / fConst0;
		fConst16 = 551.25f / fConst0;
		iConst17 = std::max<int>(1, static_cast<int>(0.025f * fConst0));
		fConst18 = 3.1415927f / static_cast<float>(iConst17);
	}
	
	virtual void instanceResetUserInterface() {
		fHslider0 = static_cast<FAUSTFLOAT>(0.6f);
		fHslider1 = static_cast<FAUSTFLOAT>(5e+02f);
		fHslider2 = static_cast<FAUSTFLOAT>(0.9f);
		fHslider3 = static_cast<FAUSTFLOAT>(262.0f);
		fHslider4 = static_cast<FAUSTFLOAT>(0.6f);
		fHslider5 = static_cast<FAUSTFLOAT>(0.0f);
	}
	
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = faust_wrap_add(l0, 1)) {
			fRec2[l0] = 0.0f;
		}
		for (int l1 = 0; l1 < 2; l1 = faust_wrap_add(l1, 1)) {
			iRec6[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = faust_wrap_add(l2, 1)) {
			fRec7[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = faust_wrap_add(l3, 1)) {
			fRec8[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = faust_wrap_add(l4, 1)) {
			fRec4[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = faust_wrap_add(l5, 1)) {
			fRec5[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = faust_wrap_add(l6, 1)) {
			fVec0[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = faust_wrap_add(l7, 1)) {
			fRec9[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = faust_wrap_add(l8, 1)) {
			fVec1[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = faust_wrap_add(l9, 1)) {
			fRec3[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = faust_wrap_add(l10, 1)) {
			fRec10[l10] = 0.0f;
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
			fRec19[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = faust_wrap_add(l20, 1)) {
			iRec20[l20] = 0;
		}
		for (int l21 = 0; l21 < 2; l21 = faust_wrap_add(l21, 1)) {
			fRec0[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = faust_wrap_add(l22, 1)) {
			fRec1[l22] = 0.0f;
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
		ui_interface->openVerticalBox("classic2_soft");
		ui_interface->addHorizontalSlider("brightness", &fHslider4, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "unit", "s");
		ui_interface->addHorizontalSlider("decay", &fHslider2, FAUSTFLOAT(0.9f), FAUSTFLOAT(0.05f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider3, "unit", "Hz");
		ui_interface->addHorizontalSlider("freq", &fHslider3, FAUSTFLOAT(262.0f), FAUSTFLOAT(8e+01f), FAUSTFLOAT(1.2e+03f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider0, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("gate", &fHslider5, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("lp", &fHslider1, FAUSTFLOAT(5e+02f), FAUSTFLOAT(2e+02f), FAUSTFLOAT(5e+03f), FAUSTFLOAT(1.0f));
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
		float fSlow6 = tanhf(fConst3 / std::max<float>(fSlow5, 0.01f));
		float fSlow7 = mydsp_faustpower2_f(fSlow6);
		float fSlow8 = static_cast<float>(fHslider3);
		float fSlow9 = fSlow7 + mydsp_faustpower2_f(std::sin(fConst1 * std::min<float>(fSlow8, fConst2))) * (1.0f - fSlow7);
		float fSlow10 = mydsp_faustpower2_f(fSlow6 + 1.0f);
		float fSlow11 = std::min<float>(4.0f * (fSlow9 / fSlow10), 3.4028235e+38f);
		float fSlow12 = std::min<float>(fConst4 * (fSlow10 / fSlow9), 3.4028235e+38f);
		float fSlow13 = static_cast<float>(fHslider4);
		float fSlow14 = mydsp_faustpower2_f(fSlow13);
		float fSlow15 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * (4e+03f * fSlow14 + 4e+02f), 1.5676547f)));
		float fSlow16 = fSlow15 + 1.4142135f;
		float fSlow17 = fSlow15 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow15 * fSlow16 + 1.0f));
		float fSlow18 = 2.0f * fSlow17;
		float fSlow19 = 2.0f * fSlow15;
		float fSlow20 = static_cast<float>(fHslider5);
		float fSlow21 = std::min<float>(fSlow6 / fSlow9, 3.4028235e+38f) + 1.0f;
		float fSlow22 = tanhf(fConst3 / std::max<float>(0.8f * fSlow5, 0.01f));
		float fSlow23 = mydsp_faustpower2_f(fSlow22);
		float fSlow24 = fSlow23 + mydsp_faustpower2_f(std::sin(fConst1 * std::min<float>(1.593f * fSlow8, fConst2))) * (1.0f - fSlow23);
		float fSlow25 = mydsp_faustpower2_f(fSlow22 + 1.0f);
		float fSlow26 = std::min<float>(4.0f * (fSlow24 / fSlow25), 3.4028235e+38f);
		float fSlow27 = std::min<float>(fConst12 * fSlow13 * (fSlow25 / fSlow24), 3.4028235e+38f);
		float fSlow28 = std::min<float>(fSlow22 / fSlow24, 3.4028235e+38f) + 1.0f;
		float fSlow29 = tanhf(fConst3 / std::max<float>(0.65f * fSlow5, 0.01f));
		float fSlow30 = mydsp_faustpower2_f(fSlow29);
		float fSlow31 = fSlow30 + mydsp_faustpower2_f(std::sin(fConst1 * std::min<float>(2.136f * fSlow8, fConst2))) * (1.0f - fSlow30);
		float fSlow32 = mydsp_faustpower2_f(fSlow29 + 1.0f);
		float fSlow33 = std::min<float>(4.0f * (fSlow31 / fSlow32), 3.4028235e+38f);
		float fSlow34 = std::min<float>(fConst13 * std::pow(fSlow13, 1.5f) * (fSlow32 / fSlow31), 3.4028235e+38f);
		float fSlow35 = std::min<float>(fSlow29 / fSlow31, 3.4028235e+38f) + 1.0f;
		float fSlow36 = tanhf(fConst3 / std::max<float>(0.55f * fSlow5, 0.01f));
		float fSlow37 = mydsp_faustpower2_f(fSlow36);
		float fSlow38 = fSlow37 + mydsp_faustpower2_f(std::sin(fConst1 * std::min<float>(2.295f * fSlow8, fConst2))) * (1.0f - fSlow37);
		float fSlow39 = mydsp_faustpower2_f(fSlow36 + 1.0f);
		float fSlow40 = std::min<float>(4.0f * (fSlow38 / fSlow39), 3.4028235e+38f);
		float fSlow41 = std::min<float>(fConst14 * fSlow14 * (fSlow39 / fSlow38), 3.4028235e+38f);
		float fSlow42 = std::min<float>(fSlow36 / fSlow38, 3.4028235e+38f) + 1.0f;
		float fSlow43 = tanhf(fConst3 / std::max<float>(0.45f * fSlow5, 0.01f));
		float fSlow44 = mydsp_faustpower2_f(fSlow43);
		float fSlow45 = fSlow44 + mydsp_faustpower2_f(std::sin(fConst1 * std::min<float>(2.653f * fSlow8, fConst2))) * (1.0f - fSlow44);
		float fSlow46 = mydsp_faustpower2_f(fSlow43 + 1.0f);
		float fSlow47 = std::min<float>(4.0f * (fSlow45 / fSlow46), 3.4028235e+38f);
		float fSlow48 = std::pow(fSlow13, 2.5f);
		float fSlow49 = std::min<float>(fConst15 * fSlow48 * (fSlow46 / fSlow45), 3.4028235e+38f);
		float fSlow50 = std::min<float>(fSlow43 / fSlow45, 3.4028235e+38f) + 1.0f;
		float fSlow51 = tanhf(fConst3 / std::max<float>(0.38f * fSlow5, 0.01f));
		float fSlow52 = mydsp_faustpower2_f(fSlow51);
		float fSlow53 = fSlow52 + mydsp_faustpower2_f(std::sin(fConst1 * std::min<float>(2.917f * fSlow8, fConst2))) * (1.0f - fSlow52);
		float fSlow54 = mydsp_faustpower2_f(fSlow51 + 1.0f);
		float fSlow55 = std::min<float>(4.0f * (fSlow53 / fSlow54), 3.4028235e+38f);
		float fSlow56 = std::min<float>(fConst16 * fSlow48 * (fSlow54 / fSlow53), 3.4028235e+38f);
		float fSlow57 = std::min<float>(fSlow51 / fSlow53, 3.4028235e+38f) + 1.0f;
		float fSlow58 = 2.0f * fSlow1;
		for (int i0 = 0; i0 < count; i0 = faust_wrap_add(i0, 1)) {
			fRec2[0] = fRec2[1] + fRec3[1];
			iRec6[0] = faust_wrap_add(12345, faust_wrap_mul(1103515245, iRec6[1]));
			float fTemp0 = 4.656613e-10f * static_cast<float>(iRec6[0]);
			float fTemp1 = fTemp0 - (fConst7 * fRec7[1] + fRec8[1]);
			fRec7[0] = fRec7[1] + fConst9 * fTemp1;
			float fTemp2 = fRec7[1] + fConst8 * fTemp1;
			fRec8[0] = fRec8[1] + fConst10 * fTemp2;
			float fTemp3 = fTemp0 + fConst6 * fTemp2 - (fRec8[1] + fSlow16 * fRec4[1] + fRec5[1]);
			fRec4[0] = fRec4[1] + fSlow18 * fTemp3;
			float fTemp4 = fRec4[1] + fSlow17 * fTemp3;
			fRec5[0] = fRec5[1] + fSlow19 * fTemp4;
			fVec0[0] = fSlow20;
			int iTemp5 = fSlow20 > fVec0[1];
			fRec9[0] = static_cast<float>(iTemp5) + fConst11 * fRec9[1];
			float fTemp6 = (fRec5[1] + fSlow15 * fTemp4) * fRec9[0];
			fVec1[0] = fTemp6;
			float fTemp7 = fTemp6 + fVec1[1];
			fRec3[0] = fRec3[1] + fSlow11 * (0.5f * fSlow12 * fTemp7 - (fRec2[1] + fRec3[1] * fSlow21));
			fRec10[0] = fRec10[1] + fRec11[1];
			fRec11[0] = fRec11[1] + fSlow26 * (0.5f * fTemp7 * fSlow27 - (fRec10[1] + fRec11[1] * fSlow28));
			fRec12[0] = fRec12[1] + fRec13[1];
			fRec13[0] = fRec13[1] + fSlow33 * (0.5f * fTemp7 * fSlow34 - (fRec12[1] + fRec13[1] * fSlow35));
			fRec14[0] = fRec14[1] + fRec15[1];
			fRec15[0] = fRec15[1] + fSlow40 * (0.5f * fTemp7 * fSlow41 - (fRec14[1] + fRec15[1] * fSlow42));
			fRec16[0] = fRec16[1] + fRec17[1];
			fRec17[0] = fRec17[1] + fSlow47 * (0.5f * fTemp7 * fSlow49 - (fRec16[1] + fRec17[1] * fSlow50));
			fRec18[0] = fRec18[1] + fRec19[1];
			fRec19[0] = fRec19[1] + fSlow55 * (0.5f * fTemp7 * fSlow56 - (fRec18[1] + fRec19[1] * fSlow57));
			iRec20[0] = faust_wrap_add(1, faust_wrap_mul(iRec20[1], faust_wrap_sub(1, iTemp5)));
			float fTemp8 = 0.098f * (fRec3[0] + fRec11[0] + fRec13[0] + fRec15[0] + fRec17[0] + fRec19[0]) * (1.0f - std::cos(fConst18 * static_cast<float>(std::min<int>(faust_wrap_add(-1, iRec20[0]), iConst17)))) - (fSlow2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fSlow4 * fTemp8;
			float fTemp9 = fRec0[1] + fSlow3 * fTemp8;
			fRec1[0] = fRec1[1] + fSlow58 * fTemp9;
			output0[i0] = static_cast<FAUSTFLOAT>(fSlow0 * (fRec1[1] + fSlow1 * fTemp9));
			fRec2[1] = fRec2[0];
			iRec6[1] = iRec6[0];
			fRec7[1] = fRec7[0];
			fRec8[1] = fRec8[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fVec0[1] = fVec0[0];
			fRec9[1] = fRec9[0];
			fVec1[1] = fVec1[0];
			fRec3[1] = fRec3[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
			fRec13[1] = fRec13[0];
			fRec14[1] = fRec14[0];
			fRec15[1] = fRec15[0];
			fRec16[1] = fRec16[0];
			fRec17[1] = fRec17[0];
			fRec18[1] = fRec18[0];
			fRec19[1] = fRec19[0];
			iRec20[1] = iRec20[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}

};

#endif
