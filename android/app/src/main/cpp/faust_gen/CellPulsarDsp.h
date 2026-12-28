/* ------------------------------------------------------------
author: "son-net spike"
name: "cell_pulsar_v3"
version: "0.3"
Code generated with Faust 2.95.5 (https://faust.grame.fr)
Compilation options: -lang cpp -fpga-mem-th 4 -ct 1 -cn CellPulsarDsp -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0
------------------------------------------------------------ */

#ifndef  __CellPulsarDsp_H__
#define  __CellPulsarDsp_H__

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
#define FAUSTCLASS CellPulsarDsp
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

class CellPulsarDspSIG0 {
	
  private:
	
	int iVec1[2];
	int iRec2[2];
	int fSampleRate;
	
  public:
	
	int getNumInputsCellPulsarDspSIG0() {
		return 0;
	}
	int getNumOutputsCellPulsarDspSIG0() {
		return 1;
	}
	
	void instanceInitCellPulsarDspSIG0(int sample_rate) {
		fSampleRate = sample_rate;
		for (int l1 = 0; l1 < 2; l1 = faust_wrap_add(l1, 1)) {
			iVec1[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = faust_wrap_add(l2, 1)) {
			iRec2[l2] = 0;
		}
	}
	
	void fillCellPulsarDspSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = faust_wrap_add(i1, 1)) {
			iVec1[0] = 1;
			iRec2[0] = (faust_wrap_add(iVec1[1], iRec2[1])) % 65536;
			table[i1] = std::sin(9.58738e-05f * static_cast<float>(iRec2[0]));
			iVec1[1] = iVec1[0];
			iRec2[1] = iRec2[0];
		}
	}

};

static CellPulsarDspSIG0* newCellPulsarDspSIG0() { return (CellPulsarDspSIG0*)new CellPulsarDspSIG0(); }
static void deleteCellPulsarDspSIG0(CellPulsarDspSIG0* dsp) { delete dsp; }

static float ftbl0CellPulsarDspSIG0[65536];
static float CellPulsarDsp_faustpower2_f(float value_f) {
	return value_f * value_f;
}
static float CellPulsarDsp_faustpower4_f(float value_f) {
	return value_f * value_f * value_f * value_f;
}

class CellPulsarDsp : public dsp {
	
 private:
	
	int iVec0[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	FAUSTFLOAT fHslider0;
	float fConst2;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst3;
	FAUSTFLOAT fHslider3;
	int iRec4[2];
	int iRec3[2];
	float fConst4;
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fHslider5;
	float fRec5[2];
	float fConst5;
	float fConst6;
	float fConst7;
	FAUSTFLOAT fHslider6;
	int iRec8[2];
	int iRec7[2];
	float fVec2[2];
	float fRec6[2];
	FAUSTFLOAT fHslider7;
	float fRec9[2];
	FAUSTFLOAT fHslider8;
	int iRec12[2];
	int iRec11[2];
	float fVec3[2];
	float fRec10[2];
	FAUSTFLOAT fHslider9;
	float fRec13[2];
	FAUSTFLOAT fHslider10;
	int iRec16[2];
	int iRec15[2];
	float fVec4[2];
	float fRec14[2];
	float fConst8;
	float fConst9;
	float fConst10;
	float fRec17[2];
	float fRec18[2];
	FAUSTFLOAT fHslider11;
	float fVec5[2];
	float fRec19[2];
	float fRec20[2];
	float fRec21[2];
	float fRec22[2];
	float fRec23[2];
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
	float fConst29;
	float fConst30;
	float fConst31;
	float fConst32;
	FAUSTFLOAT fHslider12;
	float fConst33;
	float fConst34;
	float fConst35;
	float fConst36;
	float fConst37;
	int iRec26[2];
	float fRec24[2];
	float fConst38;
	float fRec25[2];
	float fConst39;
	float fRec27[2];
	float fConst40;
	float fRec28[2];
	float fRec0[2];
	float fRec1[2];
	
 public:
	CellPulsarDsp() {
	}
	
	CellPulsarDsp(const CellPulsarDsp&) = default;
	
	virtual ~CellPulsarDsp() = default;
	
	CellPulsarDsp& operator=(const CellPulsarDsp&) = default;
	
	void metadata(Meta* m) { 
		m->declare("author", "son-net spike");
		m->declare("basics.lib/name", "Faust Basic Element Library");
		m->declare("basics.lib/version", "1.23.10");
		m->declare("compile_options", "-lang cpp -fpga-mem-th 4 -ct 1 -cn CellPulsarDsp -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0");
		m->declare("description", "Pulsar/formant drone v3: copy of v2 with exciter default fixed to 2 (near-additive sine fundamental + softly driven formant resonators, the least static). Lower pitch / transposed formants are set by host params (f0, formant*_freq). Three exciters: (0) wide raised-cosine pulse train into 3 formant resonators, (1) granular windowed-sine grains at the formant frequencies repeating at f0, (2) sine fundamental + formant resonators softly driven near-additive. Lower-Q formants, breath off by default, gentle post lowpass.");
		m->declare("filename", "cell_pulsar_v3.dsp");
		m->declare("filters.lib/_tanhalf:author", "Julius O. Smith III");
		m->declare("filters.lib/_tanhalf:license", "MIT");
		m->declare("filters.lib/bandpass0_bandstop1:author", "Julius O. Smith III");
		m->declare("filters.lib/bandpass0_bandstop1:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/bandpass0_bandstop1:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/bandpass:author", "Julius O. Smith III");
		m->declare("filters.lib/bandpass:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/bandpass:license", "LicenseRef-STK-4.3");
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
		m->declare("filters.lib/tf1s:author", "Julius O. Smith III");
		m->declare("filters.lib/tf1s:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf1s:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/tf2sb:author", "Julius O. Smith III");
		m->declare("filters.lib/tf2sb:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf2sb:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/version", "1.13.7");
		m->declare("maths.lib/author", "GRAME");
		m->declare("maths.lib/copyright", "GRAME");
		m->declare("maths.lib/license", "LicenseRef-LGPL-2.1-or-later-with-Faust-exception");
		m->declare("maths.lib/name", "Faust Math Library");
		m->declare("maths.lib/version", "2.9.6");
		m->declare("name", "cell_pulsar_v3");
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
		m->declare("routes.lib/name", "Faust Signal Routing Library");
		m->declare("routes.lib/version", "1.4.1");
		m->declare("signals.lib/name", "Faust Routing Library");
		m->declare("signals.lib/version", "1.8.3");
		m->declare("version", "0.3");
	}

	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	
	static void classInit(int sample_rate) {
		CellPulsarDspSIG0* sig0 = newCellPulsarDspSIG0();
		sig0->instanceInitCellPulsarDspSIG0(sample_rate);
		sig0->fillCellPulsarDspSIG0(65536, ftbl0CellPulsarDspSIG0);
		deleteCellPulsarDspSIG0(sig0);
	}
	
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, static_cast<float>(fSampleRate)));
		fConst1 = 3.1415927f / fConst0;
		fConst2 = 0.45f * fConst0;
		fConst3 = 1.0f / fConst0;
		fConst4 = 15.707963f / fConst0;
		fConst5 = 3.4538777f / fConst0;
		fConst6 = 0.42f * fConst0;
		fConst7 = 11025.0f / fConst0;
		fConst8 = std::tan(std::max<float>(0.0f, std::min<float>(62.831852f / fConst0, 1.5676547f)));
		fConst9 = std::min<float>(3.4028235e+38f, 1.0f / (fConst8 + 1.0f));
		fConst10 = 2.0f * fConst8 * fConst9;
		fConst11 = fConst0 * std::tan(std::max<float>(0.0f, std::min<float>(10995.574f / fConst0, 1.5676547f)));
		fConst12 = 2.0f * fConst11;
		fConst13 = std::sqrt(2.0f * fConst11 * std::min<float>(fConst12, 2.0f * fConst0 * std::tan(std::max<float>(0.0f, std::min<float>(1570.7964f / fConst0, 1.5676547f)))));
		fConst14 = std::max<float>(std::max<float>(0.0f, fConst12 - CellPulsarDsp_faustpower2_f(fConst13) / std::max<float>(fConst12, 1.1754944e-38f)), 0.0005f * fConst13);
		fConst15 = std::max<float>(1.1754944e-38f, std::max<float>(fConst14, fConst13));
		fConst16 = std::min<float>(1.0f, fConst14 / fConst15);
		fConst17 = CellPulsarDsp_faustpower2_f(fConst16);
		fConst18 = 2.220446e-16f * fConst17 + 4.0f * CellPulsarDsp_faustpower2_f(std::min<float>(1.0f, fConst13 / fConst15));
		fConst19 = std::max<float>(1.1754944e-38f, std::sqrt(0.5f * (std::sqrt(CellPulsarDsp_faustpower2_f(fConst18) + CellPulsarDsp_faustpower4_f(fConst16)) + std::fabs(-fConst18))));
		fConst20 = ((1) ? 0.5f * (std::fabs(-fConst17) / fConst19) : fConst19);
		fConst21 = ((1) ? ((1) ? -fConst19 : fConst19) : -(0.5f * (fConst17 / fConst19)));
		fConst22 = static_cast<float>((((fConst16 * (0.70710677f * fConst21 - 0.70710677f * fConst20)) < 0.0f) ? -1 : 1));
		fConst23 = 0.70710677f * fConst16;
		fConst24 = std::max<float>(1.1754944e-38f, fConst15 * std::max<float>(1.1754944e-38f, std::sqrt(0.25f * (CellPulsarDsp_faustpower2_f(fConst20 * fConst22 - fConst23) + CellPulsarDsp_faustpower2_f(fConst23 + fConst21 * fConst22)))));
		fConst25 = CellPulsarDsp_faustpower2_f(std::min<float>(1.0f, fConst13 / fConst24));
		fConst26 = fConst24 * fConst25;
		fConst27 = std::min<float>(3.4028235e+38f, fConst14 / fConst24);
		fConst28 = 1.4142135f * (fConst27 / (fConst25 + 1.0f));
		fConst29 = fConst26 / fConst0;
		fConst30 = fConst28 + 0.5f * fConst29;
		fConst31 = 0.5f * (fConst26 * fConst30 / fConst0) + 1.0f;
		fConst32 = 0.9f / fConst31;
		fConst33 = fConst24 / fConst0;
		fConst34 = 0.5f * fConst33;
		fConst35 = fConst34 + fConst28;
		fConst36 = fConst24 / (fConst0 * (0.5f * (fConst24 * fConst35 / fConst0) + 1.0f));
		fConst37 = 4.656613e-10f * fConst27;
		fConst38 = 0.5f * fConst36;
		fConst39 = fConst26 / (fConst0 * fConst31);
		fConst40 = 0.5f * fConst39;
	}
	
	virtual void instanceResetUserInterface() {
		fHslider0 = static_cast<FAUSTFLOAT>(1.2e+03f);
		fHslider1 = static_cast<FAUSTFLOAT>(0.7f);
		fHslider2 = static_cast<FAUSTFLOAT>(2.0f);
		fHslider3 = static_cast<FAUSTFLOAT>(73.0f);
		fHslider4 = static_cast<FAUSTFLOAT>(5.0f);
		fHslider5 = static_cast<FAUSTFLOAT>(7.3e+02f);
		fHslider6 = static_cast<FAUSTFLOAT>(1.0f);
		fHslider7 = static_cast<FAUSTFLOAT>(1.09e+03f);
		fHslider8 = static_cast<FAUSTFLOAT>(0.55f);
		fHslider9 = static_cast<FAUSTFLOAT>(2.44e+03f);
		fHslider10 = static_cast<FAUSTFLOAT>(0.25f);
		fHslider11 = static_cast<FAUSTFLOAT>(0.4f);
		fHslider12 = static_cast<FAUSTFLOAT>(0.0f);
	}
	
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = faust_wrap_add(l0, 1)) {
			iVec0[l0] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = faust_wrap_add(l3, 1)) {
			iRec4[l3] = 0;
		}
		for (int l4 = 0; l4 < 2; l4 = faust_wrap_add(l4, 1)) {
			iRec3[l4] = 0;
		}
		for (int l5 = 0; l5 < 2; l5 = faust_wrap_add(l5, 1)) {
			fRec5[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = faust_wrap_add(l6, 1)) {
			iRec8[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = faust_wrap_add(l7, 1)) {
			iRec7[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = faust_wrap_add(l8, 1)) {
			fVec2[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = faust_wrap_add(l9, 1)) {
			fRec6[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = faust_wrap_add(l10, 1)) {
			fRec9[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = faust_wrap_add(l11, 1)) {
			iRec12[l11] = 0;
		}
		for (int l12 = 0; l12 < 2; l12 = faust_wrap_add(l12, 1)) {
			iRec11[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = faust_wrap_add(l13, 1)) {
			fVec3[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = faust_wrap_add(l14, 1)) {
			fRec10[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = faust_wrap_add(l15, 1)) {
			fRec13[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = faust_wrap_add(l16, 1)) {
			iRec16[l16] = 0;
		}
		for (int l17 = 0; l17 < 2; l17 = faust_wrap_add(l17, 1)) {
			iRec15[l17] = 0;
		}
		for (int l18 = 0; l18 < 2; l18 = faust_wrap_add(l18, 1)) {
			fVec4[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = faust_wrap_add(l19, 1)) {
			fRec14[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = faust_wrap_add(l20, 1)) {
			fRec17[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = faust_wrap_add(l21, 1)) {
			fRec18[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = faust_wrap_add(l22, 1)) {
			fVec5[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = faust_wrap_add(l23, 1)) {
			fRec19[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = faust_wrap_add(l24, 1)) {
			fRec20[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = faust_wrap_add(l25, 1)) {
			fRec21[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = faust_wrap_add(l26, 1)) {
			fRec22[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = faust_wrap_add(l27, 1)) {
			fRec23[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = faust_wrap_add(l28, 1)) {
			iRec26[l28] = 0;
		}
		for (int l29 = 0; l29 < 2; l29 = faust_wrap_add(l29, 1)) {
			fRec24[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = faust_wrap_add(l30, 1)) {
			fRec25[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = faust_wrap_add(l31, 1)) {
			fRec27[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = faust_wrap_add(l32, 1)) {
			fRec28[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = faust_wrap_add(l33, 1)) {
			fRec0[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = faust_wrap_add(l34, 1)) {
			fRec1[l34] = 0.0f;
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
	
	virtual CellPulsarDsp* clone() {
		return new CellPulsarDsp(*this);
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("cell_pulsar_v3");
		ui_interface->addHorizontalSlider("exciter", &fHslider2, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider3, "unit", "Hz");
		ui_interface->addHorizontalSlider("f0", &fHslider3, FAUSTFLOAT(73.0f), FAUSTFLOAT(4e+01f), FAUSTFLOAT(2e+02f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider5, "unit", "Hz");
		ui_interface->addHorizontalSlider("formant1_freq", &fHslider5, FAUSTFLOAT(7.3e+02f), FAUSTFLOAT(1.5e+02f), FAUSTFLOAT(1.2e+03f), FAUSTFLOAT(0.1f));
		ui_interface->addHorizontalSlider("formant1_gain", &fHslider6, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider7, "unit", "Hz");
		ui_interface->addHorizontalSlider("formant2_freq", &fHslider7, FAUSTFLOAT(1.09e+03f), FAUSTFLOAT(4e+02f), FAUSTFLOAT(3e+03f), FAUSTFLOAT(0.1f));
		ui_interface->addHorizontalSlider("formant2_gain", &fHslider8, FAUSTFLOAT(0.55f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider9, "unit", "Hz");
		ui_interface->addHorizontalSlider("formant3_freq", &fHslider9, FAUSTFLOAT(2.44e+03f), FAUSTFLOAT(1e+03f), FAUSTFLOAT(4.2e+03f), FAUSTFLOAT(0.1f));
		ui_interface->addHorizontalSlider("formant3_gain", &fHslider10, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("gain", &fHslider1, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("noiseMix", &fHslider12, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("outLP", &fHslider0, FAUSTFLOAT(1.2e+03f), FAUSTFLOAT(3e+02f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("pulseWidth", &fHslider11, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.05f), FAUSTFLOAT(0.6f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("q", &fHslider4, FAUSTFLOAT(5.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(4e+01f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * std::min<float>(static_cast<float>(fHslider0), fConst2), 1.5676547f)));
		float fSlow1 = fSlow0 + 1.4142135f;
		float fSlow2 = fSlow0 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * fSlow1 + 1.0f));
		float fSlow3 = 2.0f * fSlow2;
		float fSlow4 = static_cast<float>(fHslider1);
		float fSlow5 = static_cast<float>(fHslider2);
		int iSlow6 = fSlow5 < 0.5f;
		int iSlow7 = fSlow5 < 1.5f;
		float fSlow8 = fConst3 * static_cast<float>(fHslider3);
		float fSlow9 = 1.0737418e+09f * (fSlow8 - std::rint(fSlow8));
		float fSlow10 = std::floor(fSlow9);
		int iSlow11 = static_cast<int>(fSlow10);
		int iSlow12 = static_cast<int>(16777216.0f * (fSlow9 - fSlow10));
		float fSlow13 = std::max<float>(static_cast<float>(fHslider4), 0.1f);
		float fSlow14 = fConst4 / fSlow13;
		float fSlow15 = static_cast<float>(fHslider5);
		float fSlow16 = std::max<float>(fSlow15, 1.0f);
		float fSlow17 = tanhf(fConst5 / std::max<float>(0.0005f, 0.69939834f * (fSlow13 / fSlow16)));
		float fSlow18 = CellPulsarDsp_faustpower2_f(fSlow17);
		float fSlow19 = fSlow18 + CellPulsarDsp_faustpower2_f(std::sin(fConst1 * std::min<float>(fSlow15, fConst6))) * (1.0f - fSlow18);
		float fSlow20 = CellPulsarDsp_faustpower2_f(fSlow17 + 1.0f);
		float fSlow21 = std::min<float>(4.0f * (fSlow19 / fSlow20), 3.4028235e+38f);
		float fSlow22 = static_cast<float>(fHslider6);
		float fSlow23 = std::min<float>(fConst7 * fSlow22 * (fSlow20 / fSlow19), 3.4028235e+38f);
		float fSlow24 = fConst3 * fSlow15;
		float fSlow25 = 1.0737418e+09f * (fSlow24 - std::rint(fSlow24));
		float fSlow26 = std::floor(fSlow25);
		int iSlow27 = static_cast<int>(fSlow26);
		int iSlow28 = static_cast<int>(16777216.0f * (fSlow25 - fSlow26));
		float fSlow29 = std::min<float>(fSlow17 / fSlow19, 3.4028235e+38f) + 1.0f;
		float fSlow30 = static_cast<float>(fHslider7);
		float fSlow31 = std::max<float>(fSlow30, 1.0f);
		float fSlow32 = tanhf(fConst5 / std::max<float>(0.0005f, 0.69939834f * (fSlow13 / fSlow31)));
		float fSlow33 = CellPulsarDsp_faustpower2_f(fSlow32);
		float fSlow34 = fSlow33 + CellPulsarDsp_faustpower2_f(std::sin(fConst1 * std::min<float>(fSlow30, fConst6))) * (1.0f - fSlow33);
		float fSlow35 = CellPulsarDsp_faustpower2_f(fSlow32 + 1.0f);
		float fSlow36 = std::min<float>(4.0f * (fSlow34 / fSlow35), 3.4028235e+38f);
		float fSlow37 = static_cast<float>(fHslider8);
		float fSlow38 = std::min<float>(fConst7 * fSlow37 * (fSlow35 / fSlow34), 3.4028235e+38f);
		float fSlow39 = fConst3 * fSlow30;
		float fSlow40 = 1.0737418e+09f * (fSlow39 - std::rint(fSlow39));
		float fSlow41 = std::floor(fSlow40);
		int iSlow42 = static_cast<int>(fSlow41);
		int iSlow43 = static_cast<int>(16777216.0f * (fSlow40 - fSlow41));
		float fSlow44 = std::min<float>(fSlow32 / fSlow34, 3.4028235e+38f) + 1.0f;
		float fSlow45 = static_cast<float>(fHslider9);
		float fSlow46 = std::max<float>(fSlow45, 1.0f);
		float fSlow47 = tanhf(fConst5 / std::max<float>(0.0005f, 0.69939834f * (fSlow13 / fSlow46)));
		float fSlow48 = CellPulsarDsp_faustpower2_f(fSlow47);
		float fSlow49 = fSlow48 + CellPulsarDsp_faustpower2_f(std::sin(fConst1 * std::min<float>(fSlow45, fConst6))) * (1.0f - fSlow48);
		float fSlow50 = CellPulsarDsp_faustpower2_f(fSlow47 + 1.0f);
		float fSlow51 = std::min<float>(4.0f * (fSlow49 / fSlow50), 3.4028235e+38f);
		float fSlow52 = static_cast<float>(fHslider10);
		float fSlow53 = std::min<float>(fConst7 * fSlow52 * (fSlow50 / fSlow49), 3.4028235e+38f);
		float fSlow54 = fConst3 * fSlow45;
		float fSlow55 = 1.0737418e+09f * (fSlow54 - std::rint(fSlow54));
		float fSlow56 = std::floor(fSlow55);
		int iSlow57 = static_cast<int>(fSlow56);
		int iSlow58 = static_cast<int>(16777216.0f * (fSlow55 - fSlow56));
		float fSlow59 = std::min<float>(fSlow47 / fSlow49, 3.4028235e+38f) + 1.0f;
		float fSlow60 = std::min<float>(0.6f, std::max<float>(0.05f, static_cast<float>(fHslider11)));
		float fSlow61 = std::min<float>(0.05f, 0.5f * fSlow60);
		float fSlow62 = fSlow61 - fSlow60;
		float fSlow63 = fSlow60 - fSlow61;
		float fSlow64 = 1.8725352e-07f / fSlow61;
		float fSlow65 = 3.1415927f / fSlow61;
		float fSlow66 = fConst32 * static_cast<float>(fHslider12);
		float fSlow67 = 2.0f * fSlow0;
		for (int i0 = 0; i0 < count; i0 = faust_wrap_add(i0, 1)) {
			iVec0[0] = 1;
			int iTemp0 = faust_wrap_sub(1, iVec0[1]);
			int iTemp1 = faust_wrap_add(iSlow12, iRec4[1]);
			iRec4[0] = ((iTemp0) ? 0 : iTemp1 & 16777215);
			iRec3[0] = ((iTemp0) ? 0 : (faust_wrap_add(iSlow11, faust_wrap_add(iRec3[1], iTemp1 >> 24))) & 1073741823);
			float fTemp2 = static_cast<float>(iRec3[0] >> 6);
			float fTemp3 = 0.35f * ftbl0CellPulsarDspSIG0[std::max<int>(0, std::min<int>(static_cast<int>(0.00390625f * fTemp2), 65535))];
			fRec5[0] = fRec5[1] + fRec6[1];
			int iTemp4 = faust_wrap_add(iSlow28, iRec8[1]);
			iRec8[0] = ((iTemp0) ? 0 : iTemp4 & 16777215);
			iRec7[0] = ((iTemp0) ? 0 : (faust_wrap_add(iSlow27, faust_wrap_add(iRec7[1], iTemp4 >> 24))) & 1073741823);
			float fTemp5 = ftbl0CellPulsarDspSIG0[std::max<int>(0, std::min<int>(static_cast<int>(0.00390625f * static_cast<float>(iRec7[0] >> 6)), 65535))];
			fVec2[0] = fTemp5;
			fRec6[0] = fRec6[1] + fSlow21 * (0.07f * fSlow23 * (fTemp5 + fVec2[1]) - (fRec5[1] + fRec6[1] * fSlow29));
			fRec9[0] = fRec9[1] + fRec10[1];
			int iTemp6 = faust_wrap_add(iSlow43, iRec12[1]);
			iRec12[0] = ((iTemp0) ? 0 : iTemp6 & 16777215);
			iRec11[0] = ((iTemp0) ? 0 : (faust_wrap_add(iSlow42, faust_wrap_add(iRec11[1], iTemp6 >> 24))) & 1073741823);
			float fTemp7 = ftbl0CellPulsarDspSIG0[std::max<int>(0, std::min<int>(static_cast<int>(0.00390625f * static_cast<float>(iRec11[0] >> 6)), 65535))];
			fVec3[0] = fTemp7;
			fRec10[0] = fRec10[1] + fSlow36 * (0.07f * fSlow38 * (fTemp7 + fVec3[1]) - (fRec9[1] + fRec10[1] * fSlow44));
			fRec13[0] = fRec13[1] + fRec14[1];
			int iTemp8 = faust_wrap_add(iSlow58, iRec16[1]);
			iRec16[0] = ((iTemp0) ? 0 : iTemp8 & 16777215);
			iRec15[0] = ((iTemp0) ? 0 : (faust_wrap_add(iSlow57, faust_wrap_add(iRec15[1], iTemp8 >> 24))) & 1073741823);
			float fTemp9 = ftbl0CellPulsarDspSIG0[std::max<int>(0, std::min<int>(static_cast<int>(0.00390625f * static_cast<float>(iRec15[0] >> 6)), 65535))];
			fVec4[0] = fTemp9;
			fRec14[0] = fRec14[1] + fSlow51 * (0.07f * fSlow53 * (fTemp9 + fVec4[1]) - (fRec13[1] + fRec14[1] * fSlow59));
			float fTemp10 = 5.9604645e-08f * fTemp2;
			float fTemp11 = 1.0f + fTemp10;
			float fTemp12 = 0.225f * (fTemp3 + fSlow22 * fTemp5 + fSlow37 * fTemp7 + fSlow52 * fTemp9) * (1.0f - std::cos(2.4967136e-07f * fTemp2) + static_cast<float>((0.6666667f * fTemp11) < 1.0f) * (1.0f - std::cos(4.1887903f * fTemp11))) - fRec17[1];
			fRec17[0] = fRec17[1] + fConst10 * fTemp12;
			fRec18[0] = fRec18[1] + fRec19[1];
			float fTemp13 = static_cast<float>((fTemp10 >= fSlow61) * (fTemp10 <= fSlow63)) + 0.5f * (static_cast<float>(fTemp10 < fSlow61) * (1.0f - std::cos(fSlow64 * fTemp2)) + static_cast<float>((fTemp10 > fSlow63) * (fTemp10 < fSlow60)) * (1.0f - std::cos(fSlow65 * (fSlow60 - fTemp10))));
			fVec5[0] = fSlow62 + fTemp13;
			float fTemp14 = fSlow62 + fTemp13 + fVec5[1];
			fRec19[0] = fRec19[1] + fSlow21 * (fSlow23 * fTemp14 - (fRec18[1] + fSlow29 * fRec19[1]));
			fRec20[0] = fRec20[1] + fRec21[1];
			fRec21[0] = fRec21[1] + fSlow36 * (fSlow38 * fTemp14 - (fRec20[1] + fSlow44 * fRec21[1]));
			fRec22[0] = fRec22[1] + fRec23[1];
			fRec23[0] = fRec23[1] + fSlow51 * (fSlow53 * fTemp14 - (fRec22[1] + fSlow59 * fRec23[1]));
			iRec26[0] = faust_wrap_add(12345, faust_wrap_mul(1103515245, iRec26[1]));
			float fTemp15 = fConst37 * static_cast<float>(iRec26[0]) - (fConst35 * fRec24[1] + fRec25[1]);
			fRec24[0] = fRec24[1] + fConst36 * fTemp15;
			float fTemp16 = fRec24[1] + fConst38 * fTemp15;
			fRec25[0] = fRec25[1] + fConst33 * fTemp16;
			float fTemp17 = fConst27 * (fRec25[1] + fConst34 * fTemp16) - (fConst30 * fRec27[1] + fRec28[1]);
			fRec27[0] = fRec27[1] + fConst39 * fTemp17;
			fRec28[0] = fRec28[1] + fConst29 * (fRec27[1] + fConst40 * fTemp17);
			float fTemp18 = fSlow4 * (((iSlow6) ? fSlow14 * (fSlow16 * fRec19[0] + fSlow31 * fRec21[0] + fSlow46 * fRec23[0]) : ((iSlow7) ? fConst9 * fTemp12 : fTemp3 + fSlow14 * (fSlow16 * fRec6[0] + fSlow31 * fRec10[0] + fSlow46 * fRec14[0]))) + fSlow66 * fTemp17) - (fSlow1 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fSlow3 * fTemp18;
			float fTemp19 = fRec0[1] + fSlow2 * fTemp18;
			fRec1[0] = fRec1[1] + fSlow67 * fTemp19;
			output0[i0] = static_cast<FAUSTFLOAT>(fRec1[1] + fSlow0 * fTemp19);
			iVec0[1] = iVec0[0];
			iRec4[1] = iRec4[0];
			iRec3[1] = iRec3[0];
			fRec5[1] = fRec5[0];
			iRec8[1] = iRec8[0];
			iRec7[1] = iRec7[0];
			fVec2[1] = fVec2[0];
			fRec6[1] = fRec6[0];
			fRec9[1] = fRec9[0];
			iRec12[1] = iRec12[0];
			iRec11[1] = iRec11[0];
			fVec3[1] = fVec3[0];
			fRec10[1] = fRec10[0];
			fRec13[1] = fRec13[0];
			iRec16[1] = iRec16[0];
			iRec15[1] = iRec15[0];
			fVec4[1] = fVec4[0];
			fRec14[1] = fRec14[0];
			fRec17[1] = fRec17[0];
			fRec18[1] = fRec18[0];
			fVec5[1] = fVec5[0];
			fRec19[1] = fRec19[0];
			fRec20[1] = fRec20[0];
			fRec21[1] = fRec21[0];
			fRec22[1] = fRec22[0];
			fRec23[1] = fRec23[0];
			iRec26[1] = iRec26[0];
			fRec24[1] = fRec24[0];
			fRec25[1] = fRec25[0];
			fRec27[1] = fRec27[0];
			fRec28[1] = fRec28[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}

};

#endif
