/* ------------------------------------------------------------
author: "son-net spike"
name: "cell_pulsar"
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
static float mydsp_faustpower4_f(float value_f) {
	return value_f * value_f * value_f * value_f;
}

class mydsp : public dsp {
	
 private:
	
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	int iVec0[2];
	float fRec0[2];
	float fConst2;
	float fConst3;
	float fConst4;
	float fConst5;
	FAUSTFLOAT fHslider3;
	float fConst6;
	FAUSTFLOAT fHslider4;
	int iRec3[2];
	int iRec2[2];
	float fVec1[2];
	float fRec1[2];
	FAUSTFLOAT fHslider5;
	float fRec4[2];
	FAUSTFLOAT fHslider6;
	float fRec5[2];
	FAUSTFLOAT fHslider7;
	float fRec6[2];
	FAUSTFLOAT fHslider8;
	float fRec7[2];
	float fConst7;
	float fConst8;
	float fConst9;
	float fConst10;
	float fConst11;
	float fConst12;
	float fConst13;
	float fConst14;
	float fConst15;
	float fConst16;
	float fConst17;
	float fConst18;
	float fConst19;
	float fConst20;
	float fConst21;
	float fConst22;
	float fConst23;
	float fConst24;
	float fConst25;
	float fConst26;
	float fConst27;
	float fConst28;
	FAUSTFLOAT fHslider9;
	float fConst29;
	float fConst30;
	float fConst31;
	float fConst32;
	float fConst33;
	int iRec10[2];
	float fRec8[2];
	float fConst34;
	float fRec9[2];
	float fConst35;
	float fRec11[2];
	float fConst36;
	float fRec12[2];
	
 public:
	mydsp() {
	}
	
	mydsp(const mydsp&) = default;
	
	virtual ~mydsp() = default;
	
	mydsp& operator=(const mydsp&) = default;
	
	void metadata(Meta* m) { 
		m->declare("author", "son-net spike");
		m->declare("compile_options", "-lang cpp -fpga-mem-th 4 -ct 1 -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0");
		m->declare("description", "Pulsar/formant drone for cellular RATs. Raised-cosine glottal pulse train at f0 drives three parallel modal formant resonators, plus band-passed noise breath.");
		m->declare("filename", "cell_pulsar.dsp");
		m->declare("filters.lib/bandpass0_bandstop1:author", "Julius O. Smith III");
		m->declare("filters.lib/bandpass0_bandstop1:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/bandpass0_bandstop1:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/bandpass:author", "Julius O. Smith III");
		m->declare("filters.lib/bandpass:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/bandpass:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/name", "Faust Filters Library");
		m->declare("filters.lib/tf2sb:author", "Julius O. Smith III");
		m->declare("filters.lib/tf2sb:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf2sb:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/version", "1.13.7");
		m->declare("maths.lib/author", "GRAME");
		m->declare("maths.lib/copyright", "GRAME");
		m->declare("maths.lib/license", "LicenseRef-LGPL-2.1-or-later-with-Faust-exception");
		m->declare("maths.lib/name", "Faust Math Library");
		m->declare("maths.lib/version", "2.9.6");
		m->declare("name", "cell_pulsar");
		m->declare("noises.lib/name", "Faust Noise Generator Library");
		m->declare("noises.lib/version", "1.9.3");
		m->declare("oscillators.lib/lf_sawpos:author", "Bart Brouns, revised by Stéphane Letz");
		m->declare("oscillators.lib/lf_sawpos:licence", "LicenseRef-STK-4.3");
		m->declare("oscillators.lib/name", "Faust Oscillator Library");
		m->declare("oscillators.lib/version", "1.9.6");
		m->declare("physmodels.lib/name", "Faust Physical Models Library");
		m->declare("physmodels.lib/version", "1.2.15");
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
		fConst1 = 15.707963f / fConst0;
		fConst2 = 3.4538777f / fConst0;
		fConst3 = 3.1415927f / fConst0;
		fConst4 = 0.42f * fConst0;
		fConst5 = 11025.0f / fConst0;
		fConst6 = 1.0f / fConst0;
		fConst7 = fConst0 * std::tan(std::max<float>(0.0f, std::min<float>(10995.574f / fConst0, 1.5676547f)));
		fConst8 = 2.0f * fConst7;
		fConst9 = std::sqrt(2.0f * fConst7 * std::min<float>(fConst8, 2.0f * fConst0 * std::tan(std::max<float>(0.0f, std::min<float>(1570.7964f / fConst0, 1.5676547f)))));
		fConst10 = std::max<float>(std::max<float>(0.0f, fConst8 - mydsp_faustpower2_f(fConst9) / std::max<float>(fConst8, 1.1754944e-38f)), 0.0005f * fConst9);
		fConst11 = std::max<float>(1.1754944e-38f, std::max<float>(fConst10, fConst9));
		fConst12 = std::min<float>(1.0f, fConst10 / fConst11);
		fConst13 = mydsp_faustpower2_f(fConst12);
		fConst14 = 2.220446e-16f * fConst13 + 4.0f * mydsp_faustpower2_f(std::min<float>(1.0f, fConst9 / fConst11));
		fConst15 = std::max<float>(1.1754944e-38f, std::sqrt(0.5f * (std::sqrt(mydsp_faustpower2_f(fConst14) + mydsp_faustpower4_f(fConst12)) + std::fabs(-fConst14))));
		fConst16 = ((1) ? 0.5f * (std::fabs(-fConst13) / fConst15) : fConst15);
		fConst17 = ((1) ? ((1) ? -fConst15 : fConst15) : -(0.5f * (fConst13 / fConst15)));
		fConst18 = static_cast<float>((((fConst12 * (0.70710677f * fConst17 - 0.70710677f * fConst16)) < 0.0f) ? -1 : 1));
		fConst19 = 0.70710677f * fConst12;
		fConst20 = std::max<float>(1.1754944e-38f, fConst11 * std::max<float>(1.1754944e-38f, std::sqrt(0.25f * (mydsp_faustpower2_f(fConst16 * fConst18 - fConst19) + mydsp_faustpower2_f(fConst19 + fConst17 * fConst18)))));
		fConst21 = mydsp_faustpower2_f(std::min<float>(1.0f, fConst9 / fConst20));
		fConst22 = fConst20 * fConst21;
		fConst23 = std::min<float>(3.4028235e+38f, fConst10 / fConst20);
		fConst24 = 1.4142135f * (fConst23 / (fConst21 + 1.0f));
		fConst25 = fConst22 / fConst0;
		fConst26 = fConst24 + 0.5f * fConst25;
		fConst27 = 0.5f * (fConst22 * fConst26 / fConst0) + 1.0f;
		fConst28 = 0.9f / fConst27;
		fConst29 = fConst20 / fConst0;
		fConst30 = 0.5f * fConst29;
		fConst31 = fConst30 + fConst24;
		fConst32 = fConst20 / (fConst0 * (0.5f * (fConst20 * fConst31 / fConst0) + 1.0f));
		fConst33 = 4.656613e-10f * fConst23;
		fConst34 = 0.5f * fConst32;
		fConst35 = fConst22 / (fConst0 * fConst27);
		fConst36 = 0.5f * fConst35;
	}
	
	virtual void instanceResetUserInterface() {
		fHslider0 = static_cast<FAUSTFLOAT>(0.7f);
		fHslider1 = static_cast<FAUSTFLOAT>(1e+01f);
		fHslider2 = static_cast<FAUSTFLOAT>(7.3e+02f);
		fHslider3 = static_cast<FAUSTFLOAT>(1.0f);
		fHslider4 = static_cast<FAUSTFLOAT>(73.0f);
		fHslider5 = static_cast<FAUSTFLOAT>(1.09e+03f);
		fHslider6 = static_cast<FAUSTFLOAT>(0.55f);
		fHslider7 = static_cast<FAUSTFLOAT>(2.44e+03f);
		fHslider8 = static_cast<FAUSTFLOAT>(0.25f);
		fHslider9 = static_cast<FAUSTFLOAT>(0.15f);
	}
	
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = faust_wrap_add(l0, 1)) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = faust_wrap_add(l1, 1)) {
			fRec0[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = faust_wrap_add(l2, 1)) {
			iRec3[l2] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = faust_wrap_add(l3, 1)) {
			iRec2[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = faust_wrap_add(l4, 1)) {
			fVec1[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = faust_wrap_add(l5, 1)) {
			fRec1[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = faust_wrap_add(l6, 1)) {
			fRec4[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = faust_wrap_add(l7, 1)) {
			fRec5[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = faust_wrap_add(l8, 1)) {
			fRec6[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = faust_wrap_add(l9, 1)) {
			fRec7[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = faust_wrap_add(l10, 1)) {
			iRec10[l10] = 0;
		}
		for (int l11 = 0; l11 < 2; l11 = faust_wrap_add(l11, 1)) {
			fRec8[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = faust_wrap_add(l12, 1)) {
			fRec9[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = faust_wrap_add(l13, 1)) {
			fRec11[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = faust_wrap_add(l14, 1)) {
			fRec12[l14] = 0.0f;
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
		ui_interface->openVerticalBox("cell_pulsar");
		ui_interface->declare(&fHslider4, "unit", "Hz");
		ui_interface->addHorizontalSlider("f0", &fHslider4, FAUSTFLOAT(73.0f), FAUSTFLOAT(4e+01f), FAUSTFLOAT(2e+02f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("formant1_freq", &fHslider2, FAUSTFLOAT(7.3e+02f), FAUSTFLOAT(1.5e+02f), FAUSTFLOAT(1.2e+03f), FAUSTFLOAT(0.1f));
		ui_interface->addHorizontalSlider("formant1_gain", &fHslider3, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider5, "unit", "Hz");
		ui_interface->addHorizontalSlider("formant2_freq", &fHslider5, FAUSTFLOAT(1.09e+03f), FAUSTFLOAT(4e+02f), FAUSTFLOAT(3e+03f), FAUSTFLOAT(0.1f));
		ui_interface->addHorizontalSlider("formant2_gain", &fHslider6, FAUSTFLOAT(0.55f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider7, "unit", "Hz");
		ui_interface->addHorizontalSlider("formant3_freq", &fHslider7, FAUSTFLOAT(2.44e+03f), FAUSTFLOAT(1e+03f), FAUSTFLOAT(4.2e+03f), FAUSTFLOAT(0.1f));
		ui_interface->addHorizontalSlider("formant3_gain", &fHslider8, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("gain", &fHslider0, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("noiseMix", &fHslider9, FAUSTFLOAT(0.15f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("q", &fHslider1, FAUSTFLOAT(1e+01f), FAUSTFLOAT(1.0f), FAUSTFLOAT(4e+01f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = static_cast<float>(fHslider0);
		float fSlow1 = std::max<float>(static_cast<float>(fHslider1), 0.1f);
		float fSlow2 = fConst1 / fSlow1;
		float fSlow3 = static_cast<float>(fHslider2);
		float fSlow4 = std::max<float>(fSlow3, 1.0f);
		float fSlow5 = tanhf(fConst2 / std::max<float>(0.0005f, 0.69939834f * (fSlow1 / fSlow4)));
		float fSlow6 = mydsp_faustpower2_f(fSlow5);
		float fSlow7 = fSlow6 + mydsp_faustpower2_f(std::sin(fConst3 * std::min<float>(fSlow3, fConst4))) * (1.0f - fSlow6);
		float fSlow8 = mydsp_faustpower2_f(fSlow5 + 1.0f);
		float fSlow9 = std::min<float>(4.0f * (fSlow7 / fSlow8), 3.4028235e+38f);
		float fSlow10 = std::min<float>(fConst5 * static_cast<float>(fHslider3) * (fSlow8 / fSlow7), 3.4028235e+38f);
		float fSlow11 = fConst6 * static_cast<float>(fHslider4);
		float fSlow12 = 1.0737418e+09f * (fSlow11 - std::rint(fSlow11));
		float fSlow13 = std::floor(fSlow12);
		int iSlow14 = static_cast<int>(fSlow13);
		int iSlow15 = static_cast<int>(16777216.0f * (fSlow12 - fSlow13));
		float fSlow16 = std::min<float>(fSlow5 / fSlow7, 3.4028235e+38f) + 1.0f;
		float fSlow17 = static_cast<float>(fHslider5);
		float fSlow18 = std::max<float>(fSlow17, 1.0f);
		float fSlow19 = tanhf(fConst2 / std::max<float>(0.0005f, 0.69939834f * (fSlow1 / fSlow18)));
		float fSlow20 = mydsp_faustpower2_f(fSlow19);
		float fSlow21 = fSlow20 + mydsp_faustpower2_f(std::sin(fConst3 * std::min<float>(fSlow17, fConst4))) * (1.0f - fSlow20);
		float fSlow22 = mydsp_faustpower2_f(fSlow19 + 1.0f);
		float fSlow23 = std::min<float>(4.0f * (fSlow21 / fSlow22), 3.4028235e+38f);
		float fSlow24 = std::min<float>(fConst5 * static_cast<float>(fHslider6) * (fSlow22 / fSlow21), 3.4028235e+38f);
		float fSlow25 = std::min<float>(fSlow19 / fSlow21, 3.4028235e+38f) + 1.0f;
		float fSlow26 = static_cast<float>(fHslider7);
		float fSlow27 = std::max<float>(fSlow26, 1.0f);
		float fSlow28 = tanhf(fConst2 / std::max<float>(0.0005f, 0.69939834f * (fSlow1 / fSlow27)));
		float fSlow29 = mydsp_faustpower2_f(fSlow28);
		float fSlow30 = fSlow29 + mydsp_faustpower2_f(std::sin(fConst3 * std::min<float>(fSlow26, fConst4))) * (1.0f - fSlow29);
		float fSlow31 = mydsp_faustpower2_f(fSlow28 + 1.0f);
		float fSlow32 = std::min<float>(4.0f * (fSlow30 / fSlow31), 3.4028235e+38f);
		float fSlow33 = std::min<float>(fConst5 * static_cast<float>(fHslider8) * (fSlow31 / fSlow30), 3.4028235e+38f);
		float fSlow34 = std::min<float>(fSlow28 / fSlow30, 3.4028235e+38f) + 1.0f;
		float fSlow35 = fConst28 * static_cast<float>(fHslider9);
		for (int i0 = 0; i0 < count; i0 = faust_wrap_add(i0, 1)) {
			iVec0[0] = 1;
			fRec0[0] = fRec0[1] + fRec1[1];
			int iTemp0 = faust_wrap_sub(1, iVec0[1]);
			int iTemp1 = faust_wrap_add(iSlow15, iRec3[1]);
			iRec3[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			iRec2[0] = ((iTemp0) ? 0 : (faust_wrap_add(iSlow14, faust_wrap_add(iRec2[1], iTemp1 >> 24))) & 1073741823);
			float fTemp2 = static_cast<float>(iRec2[0] >> 6);
			float fTemp3 = 0.5f * static_cast<float>((6.622738e-07f * fTemp2) < 1.0f) * (1.0f - std::cos(4.1611893e-06f * fTemp2));
			fVec1[0] = -0.045f + fTemp3;
			float fTemp4 = -0.045f + fTemp3 + fVec1[1];
			fRec1[0] = fRec1[1] + fSlow9 * (fSlow10 * fTemp4 - (fRec0[1] + fRec1[1] * fSlow16));
			fRec4[0] = fRec4[1] + fRec5[1];
			fRec5[0] = fRec5[1] + fSlow23 * (fTemp4 * fSlow24 - (fRec4[1] + fRec5[1] * fSlow25));
			fRec6[0] = fRec6[1] + fRec7[1];
			fRec7[0] = fRec7[1] + fSlow32 * (fTemp4 * fSlow33 - (fRec6[1] + fRec7[1] * fSlow34));
			iRec10[0] = faust_wrap_add(12345, faust_wrap_mul(1103515245, iRec10[1]));
			float fTemp5 = fConst33 * static_cast<float>(iRec10[0]) - (fConst31 * fRec8[1] + fRec9[1]);
			fRec8[0] = fRec8[1] + fConst32 * fTemp5;
			float fTemp6 = fRec8[1] + fConst34 * fTemp5;
			fRec9[0] = fRec9[1] + fConst29 * fTemp6;
			float fTemp7 = fConst23 * (fRec9[1] + fConst30 * fTemp6) - (fConst26 * fRec11[1] + fRec12[1]);
			fRec11[0] = fRec11[1] + fConst35 * fTemp7;
			fRec12[0] = fRec12[1] + fConst25 * (fRec11[1] + fConst36 * fTemp7);
			output0[i0] = static_cast<FAUSTFLOAT>(fSlow0 * (fSlow2 * (fSlow4 * fRec1[0] + fSlow18 * fRec5[0] + fSlow27 * fRec7[0]) + fSlow35 * fTemp7));
			iVec0[1] = iVec0[0];
			fRec0[1] = fRec0[0];
			iRec3[1] = iRec3[0];
			iRec2[1] = iRec2[0];
			fVec1[1] = fVec1[0];
			fRec1[1] = fRec1[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			iRec10[1] = iRec10[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
		}
	}

};

#endif
