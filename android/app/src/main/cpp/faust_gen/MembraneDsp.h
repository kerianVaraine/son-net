/* ------------------------------------------------------------
author: "son-net spike"
name: "cell_membrane"
version: "0.2"
Code generated with Faust 2.95.5 (https://faust.grame.fr)
Compilation options: -lang cpp -fpga-mem-th 4 -ct 1 -cn MembraneDsp -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0
------------------------------------------------------------ */

#ifndef  __MembraneDsp_H__
#define  __MembraneDsp_H__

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
#define FAUSTCLASS MembraneDsp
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

static float MembraneDsp_faustpower2_f(float value_f) {
	return value_f * value_f;
}

class MembraneDsp : public dsp {
	
 private:
	
	FAUSTFLOAT fHslider0;
	float fRec0[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	FAUSTFLOAT fHslider1;
	float fConst2;
	FAUSTFLOAT fHslider2;
	float fConst3;
	float fConst4;
	FAUSTFLOAT fHslider3;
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
	FAUSTFLOAT fHslider4;
	float fVec0[2];
	float fConst11;
	float fRec7[2];
	float fVec1[2];
	float fRec1[2];
	float fRec8[2];
	float fConst12;
	float fRec9[2];
	float fRec10[2];
	float fConst13;
	float fRec11[2];
	float fRec12[2];
	float fConst14;
	float fRec13[2];
	float fRec14[2];
	float fConst15;
	float fRec15[2];
	float fRec16[2];
	float fConst16;
	float fRec17[2];
	
 public:
	MembraneDsp() {
	}
	
	MembraneDsp(const MembraneDsp&) = default;
	
	virtual ~MembraneDsp() = default;
	
	MembraneDsp& operator=(const MembraneDsp&) = default;
	
	void metadata(Meta* m) { 
		m->declare("author", "son-net spike");
		m->declare("compile_options", "-lang cpp -fpga-mem-th 4 -ct 1 -cn MembraneDsp -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0");
		m->declare("description", "Struck circular membrane for cellular backdrop. Six clamped-membrane modes (Bessel-zero ratios 1 / 1.593 / 2.136 / 2.295 / 2.653 / 2.917) resonator bank excited by a short band-limited noise burst on the rising edge of gate; long decays, 55-240 Hz fundamental (v3: freq max raised 140 -> 240 for higher-pitch renders; DSP unchanged).");
		m->declare("filename", "cell_membrane.dsp");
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
		m->declare("name", "cell_membrane");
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
		fConst5 = std::tan(std::max<float>(0.0f, std::min<float>(78.53982f / fConst0, 1.5676547f)));
		fConst6 = -1.4142135f - fConst5;
		fConst7 = fConst5 + 1.4142135f;
		fConst8 = fConst5 * std::min<float>(3.4028235e+38f, 1.0f / (fConst5 * fConst7 + 1.0f));
		fConst9 = 2.0f * fConst8;
		fConst10 = 2.0f * fConst5;
		fConst11 = std::exp(-(690.78f / fConst0));
		fConst12 = 6063.75f / fConst0;
		fConst13 = 4189.5f / fConst0;
		fConst14 = 3307.5f / fConst0;
		fConst15 = 2205.0f / fConst0;
		fConst16 = 1433.25f / fConst0;
	}
	
	virtual void instanceResetUserInterface() {
		fHslider0 = static_cast<FAUSTFLOAT>(0.8f);
		fHslider1 = static_cast<FAUSTFLOAT>(2.5f);
		fHslider2 = static_cast<FAUSTFLOAT>(73.0f);
		fHslider3 = static_cast<FAUSTFLOAT>(0.6f);
		fHslider4 = static_cast<FAUSTFLOAT>(0.0f);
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
		for (int l18 = 0; l18 < 2; l18 = faust_wrap_add(l18, 1)) {
			fRec16[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = faust_wrap_add(l19, 1)) {
			fRec17[l19] = 0.0f;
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
	
	virtual MembraneDsp* clone() {
		return new MembraneDsp(*this);
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("cell_membrane");
		ui_interface->addHorizontalSlider("brightness", &fHslider3, FAUSTFLOAT(0.6f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider1, "unit", "s");
		ui_interface->addHorizontalSlider("decay", &fHslider1, FAUSTFLOAT(2.5f), FAUSTFLOAT(0.1f), FAUSTFLOAT(8.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("freq", &fHslider2, FAUSTFLOAT(73.0f), FAUSTFLOAT(55.0f), FAUSTFLOAT(2.4e+02f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("gain", &fHslider0, FAUSTFLOAT(0.8f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("gate", &fHslider4, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = 0.13f * static_cast<float>(fHslider0);
		float fSlow1 = static_cast<float>(fHslider1);
		float fSlow2 = tanhf(fConst1 / std::max<float>(fSlow1, 0.01f));
		float fSlow3 = MembraneDsp_faustpower2_f(fSlow2);
		float fSlow4 = static_cast<float>(fHslider2);
		float fSlow5 = fSlow3 + MembraneDsp_faustpower2_f(std::sin(fConst2 * std::min<float>(fSlow4, fConst3))) * (1.0f - fSlow3);
		float fSlow6 = MembraneDsp_faustpower2_f(fSlow2 + 1.0f);
		float fSlow7 = std::min<float>(4.0f * (fSlow5 / fSlow6), 3.4028235e+38f);
		float fSlow8 = std::min<float>(fConst4 * (fSlow6 / fSlow5), 3.4028235e+38f);
		float fSlow9 = static_cast<float>(fHslider3);
		float fSlow10 = MembraneDsp_faustpower2_f(fSlow9);
		float fSlow11 = std::tan(std::max<float>(0.0f, std::min<float>(fConst2 * (4e+03f * fSlow10 + 4e+02f), 1.5676547f)));
		float fSlow12 = fSlow11 + 1.4142135f;
		float fSlow13 = fSlow11 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow11 * fSlow12 + 1.0f));
		float fSlow14 = 2.0f * fSlow13;
		float fSlow15 = 2.0f * fSlow11;
		float fSlow16 = static_cast<float>(fHslider4);
		float fSlow17 = std::min<float>(fSlow2 / fSlow5, 3.4028235e+38f) + 1.0f;
		float fSlow18 = tanhf(fConst1 / std::max<float>(0.8f * fSlow1, 0.01f));
		float fSlow19 = MembraneDsp_faustpower2_f(fSlow18);
		float fSlow20 = fSlow19 + MembraneDsp_faustpower2_f(std::sin(fConst2 * std::min<float>(1.593f * fSlow4, fConst3))) * (1.0f - fSlow19);
		float fSlow21 = MembraneDsp_faustpower2_f(fSlow18 + 1.0f);
		float fSlow22 = std::min<float>(4.0f * (fSlow20 / fSlow21), 3.4028235e+38f);
		float fSlow23 = std::min<float>(fConst12 * fSlow9 * (fSlow21 / fSlow20), 3.4028235e+38f);
		float fSlow24 = std::min<float>(fSlow18 / fSlow20, 3.4028235e+38f) + 1.0f;
		float fSlow25 = tanhf(fConst1 / std::max<float>(0.65f * fSlow1, 0.01f));
		float fSlow26 = MembraneDsp_faustpower2_f(fSlow25);
		float fSlow27 = fSlow26 + MembraneDsp_faustpower2_f(std::sin(fConst2 * std::min<float>(2.136f * fSlow4, fConst3))) * (1.0f - fSlow26);
		float fSlow28 = MembraneDsp_faustpower2_f(fSlow25 + 1.0f);
		float fSlow29 = std::min<float>(4.0f * (fSlow27 / fSlow28), 3.4028235e+38f);
		float fSlow30 = std::min<float>(fConst13 * std::pow(fSlow9, 1.5f) * (fSlow28 / fSlow27), 3.4028235e+38f);
		float fSlow31 = std::min<float>(fSlow25 / fSlow27, 3.4028235e+38f) + 1.0f;
		float fSlow32 = tanhf(fConst1 / std::max<float>(0.55f * fSlow1, 0.01f));
		float fSlow33 = MembraneDsp_faustpower2_f(fSlow32);
		float fSlow34 = fSlow33 + MembraneDsp_faustpower2_f(std::sin(fConst2 * std::min<float>(2.295f * fSlow4, fConst3))) * (1.0f - fSlow33);
		float fSlow35 = MembraneDsp_faustpower2_f(fSlow32 + 1.0f);
		float fSlow36 = std::min<float>(4.0f * (fSlow34 / fSlow35), 3.4028235e+38f);
		float fSlow37 = std::min<float>(fConst14 * fSlow10 * (fSlow35 / fSlow34), 3.4028235e+38f);
		float fSlow38 = std::min<float>(fSlow32 / fSlow34, 3.4028235e+38f) + 1.0f;
		float fSlow39 = tanhf(fConst1 / std::max<float>(0.45f * fSlow1, 0.01f));
		float fSlow40 = MembraneDsp_faustpower2_f(fSlow39);
		float fSlow41 = fSlow40 + MembraneDsp_faustpower2_f(std::sin(fConst2 * std::min<float>(2.653f * fSlow4, fConst3))) * (1.0f - fSlow40);
		float fSlow42 = MembraneDsp_faustpower2_f(fSlow39 + 1.0f);
		float fSlow43 = std::min<float>(4.0f * (fSlow41 / fSlow42), 3.4028235e+38f);
		float fSlow44 = std::pow(fSlow9, 2.5f);
		float fSlow45 = std::min<float>(fConst15 * fSlow44 * (fSlow42 / fSlow41), 3.4028235e+38f);
		float fSlow46 = std::min<float>(fSlow39 / fSlow41, 3.4028235e+38f) + 1.0f;
		float fSlow47 = tanhf(fConst1 / std::max<float>(0.38f * fSlow1, 0.01f));
		float fSlow48 = MembraneDsp_faustpower2_f(fSlow47);
		float fSlow49 = fSlow48 + MembraneDsp_faustpower2_f(std::sin(fConst2 * std::min<float>(2.917f * fSlow4, fConst3))) * (1.0f - fSlow48);
		float fSlow50 = MembraneDsp_faustpower2_f(fSlow47 + 1.0f);
		float fSlow51 = std::min<float>(4.0f * (fSlow49 / fSlow50), 3.4028235e+38f);
		float fSlow52 = std::min<float>(fConst16 * fSlow44 * (fSlow50 / fSlow49), 3.4028235e+38f);
		float fSlow53 = std::min<float>(fSlow47 / fSlow49, 3.4028235e+38f) + 1.0f;
		for (int i0 = 0; i0 < count; i0 = faust_wrap_add(i0, 1)) {
			fRec0[0] = fRec0[1] + fRec1[1];
			iRec4[0] = faust_wrap_add(12345, faust_wrap_mul(1103515245, iRec4[1]));
			float fTemp0 = 4.656613e-10f * static_cast<float>(iRec4[0]);
			float fTemp1 = fTemp0 - (fConst7 * fRec5[1] + fRec6[1]);
			fRec5[0] = fRec5[1] + fConst9 * fTemp1;
			float fTemp2 = fRec5[1] + fConst8 * fTemp1;
			fRec6[0] = fRec6[1] + fConst10 * fTemp2;
			float fTemp3 = fTemp0 + fConst6 * fTemp2 - (fRec6[1] + fSlow12 * fRec2[1] + fRec3[1]);
			fRec2[0] = fRec2[1] + fSlow14 * fTemp3;
			float fTemp4 = fRec2[1] + fSlow13 * fTemp3;
			fRec3[0] = fRec3[1] + fSlow15 * fTemp4;
			fVec0[0] = fSlow16;
			fRec7[0] = static_cast<float>(fSlow16 > fVec0[1]) + fConst11 * fRec7[1];
			float fTemp5 = (fRec3[1] + fSlow11 * fTemp4) * fRec7[0];
			fVec1[0] = fTemp5;
			float fTemp6 = fTemp5 + fVec1[1];
			fRec1[0] = fRec1[1] + fSlow7 * (0.5f * fSlow8 * fTemp6 - (fRec0[1] + fRec1[1] * fSlow17));
			fRec8[0] = fRec8[1] + fRec9[1];
			fRec9[0] = fRec9[1] + fSlow22 * (0.5f * fTemp6 * fSlow23 - (fRec8[1] + fRec9[1] * fSlow24));
			fRec10[0] = fRec10[1] + fRec11[1];
			fRec11[0] = fRec11[1] + fSlow29 * (0.5f * fTemp6 * fSlow30 - (fRec10[1] + fRec11[1] * fSlow31));
			fRec12[0] = fRec12[1] + fRec13[1];
			fRec13[0] = fRec13[1] + fSlow36 * (0.5f * fTemp6 * fSlow37 - (fRec12[1] + fRec13[1] * fSlow38));
			fRec14[0] = fRec14[1] + fRec15[1];
			fRec15[0] = fRec15[1] + fSlow43 * (0.5f * fTemp6 * fSlow45 - (fRec14[1] + fRec15[1] * fSlow46));
			fRec16[0] = fRec16[1] + fRec17[1];
			fRec17[0] = fRec17[1] + fSlow51 * (0.5f * fTemp6 * fSlow52 - (fRec16[1] + fRec17[1] * fSlow53));
			output0[i0] = static_cast<FAUSTFLOAT>(fSlow0 * (fRec1[0] + fRec9[0] + fRec11[0] + fRec13[0] + fRec15[0] + fRec17[0]));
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
			fRec16[1] = fRec16[0];
			fRec17[1] = fRec17[0];
		}
	}

};

#endif
