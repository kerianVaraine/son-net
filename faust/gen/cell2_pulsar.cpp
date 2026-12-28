/* ------------------------------------------------------------
author: "son-net spike"
name: "cell2_pulsar"
version: "0.4"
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

class mydspSIG0 {
	
  private:
	
	int iVec1[2];
	int iRec2[2];
	int fSampleRate;
	
  public:
	
	int getNumInputsmydspSIG0() {
		return 0;
	}
	int getNumOutputsmydspSIG0() {
		return 1;
	}
	
	void instanceInitmydspSIG0(int sample_rate) {
		fSampleRate = sample_rate;
		for (int l1 = 0; l1 < 2; l1 = faust_wrap_add(l1, 1)) {
			iVec1[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = faust_wrap_add(l2, 1)) {
			iRec2[l2] = 0;
		}
	}
	
	void fillmydspSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = faust_wrap_add(i1, 1)) {
			iVec1[0] = 1;
			iRec2[0] = (faust_wrap_add(iVec1[1], iRec2[1])) % 65536;
			table[i1] = std::sin(9.58738e-05f * static_cast<float>(iRec2[0]));
			iVec1[1] = iVec1[0];
			iRec2[1] = iRec2[0];
		}
	}

};

static mydspSIG0* newmydspSIG0() { return (mydspSIG0*)new mydspSIG0(); }
static void deletemydspSIG0(mydspSIG0* dsp) { delete dsp; }

static float ftbl0mydspSIG0[65536];
static float mydsp_faustpower2_f(float value_f) {
	return value_f * value_f;
}
static float mydsp_faustpower4_f(float value_f) {
	return value_f * value_f * value_f * value_f;
}

class mydsp : public dsp {
	
 private:
	
	int iVec0[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	FAUSTFLOAT fHslider0;
	float fConst2;
	FAUSTFLOAT fHslider1;
	float fConst3;
	FAUSTFLOAT fHslider2;
	float fVec2[2];
	FAUSTFLOAT fHslider3;
	float fRec4[2];
	int iRec5[2];
	int iRec3[2];
	float fConst4;
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fHslider5;
	float fVec3[2];
	float fRec6[2];
	float fRec7[2];
	float fConst5;
	float fConst6;
	float fConst7;
	FAUSTFLOAT fHslider6;
	float fVec4[2];
	float fRec9[2];
	int iRec11[2];
	int iRec10[2];
	float fVec5[2];
	float fRec8[2];
	FAUSTFLOAT fHslider7;
	float fVec6[2];
	float fRec12[2];
	float fRec13[2];
	FAUSTFLOAT fHslider8;
	float fVec7[2];
	float fRec15[2];
	int iRec17[2];
	int iRec16[2];
	float fVec8[2];
	float fRec14[2];
	FAUSTFLOAT fHslider9;
	float fVec9[2];
	float fRec18[2];
	float fRec19[2];
	FAUSTFLOAT fHslider10;
	float fVec10[2];
	float fRec21[2];
	int iRec23[2];
	int iRec22[2];
	float fVec11[2];
	float fRec20[2];
	float fConst8;
	float fConst9;
	float fConst10;
	float fRec24[2];
	float fRec25[2];
	FAUSTFLOAT fHslider11;
	float fVec12[2];
	float fRec26[2];
	float fRec27[2];
	float fRec28[2];
	float fRec29[2];
	float fRec30[2];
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
	int iRec33[2];
	float fRec31[2];
	float fConst38;
	float fRec32[2];
	float fConst39;
	float fRec34[2];
	float fConst40;
	float fRec35[2];
	FAUSTFLOAT fHslider13;
	float fVec13[2];
	float fRec36[2];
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
		m->declare("basics.lib/name", "Faust Basic Element Library");
		m->declare("basics.lib/version", "1.23.10");
		m->declare("compile_options", "-lang cpp -fpga-mem-th 4 -ct 1 -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0");
		m->declare("description", "Desktop sequence variant of cell_pulsar_v3: exciter 2 (near-additive sine fundamental + softly driven formant resonators) with in-DSP one-pole smoothing (si.smooth, tau = smooth seconds, default 1.5 s) on f0, formant frequencies, formant gains and output gain so tower changes glide instead of stepping. Three exciters: (0) wide raised-cosine pulse train into 3 formant resonators, (1) granular windowed-sine grains at the formant frequencies repeating at f0, (2) sine fundamental + formant resonators softly driven near-additive (default). Source: cell_pulsar_v3.dsp; only control smoothing added. NOTE: if adopted in a host that already glides these params (faust_engine.cpp kPulsarSmoothTau = 1.5 s), use smooth ~0.01 there (or remove the host glide) or the two one-poles cascade (effective tau ~3 s).");
		m->declare("filename", "cell2_pulsar.dsp");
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
		m->declare("name", "cell2_pulsar");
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
		m->declare("version", "0.4");
	}

	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	
	static void classInit(int sample_rate) {
		mydspSIG0* sig0 = newmydspSIG0();
		sig0->instanceInitmydspSIG0(sample_rate);
		sig0->fillmydspSIG0(65536, ftbl0mydspSIG0);
		deletemydspSIG0(sig0);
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
		fConst14 = std::max<float>(std::max<float>(0.0f, fConst12 - mydsp_faustpower2_f(fConst13) / std::max<float>(fConst12, 1.1754944e-38f)), 0.0005f * fConst13);
		fConst15 = std::max<float>(1.1754944e-38f, std::max<float>(fConst14, fConst13));
		fConst16 = std::min<float>(1.0f, fConst14 / fConst15);
		fConst17 = mydsp_faustpower2_f(fConst16);
		fConst18 = 2.220446e-16f * fConst17 + 4.0f * mydsp_faustpower2_f(std::min<float>(1.0f, fConst13 / fConst15));
		fConst19 = std::max<float>(1.1754944e-38f, std::sqrt(0.5f * (std::sqrt(mydsp_faustpower2_f(fConst18) + mydsp_faustpower4_f(fConst16)) + std::fabs(-fConst18))));
		fConst20 = ((1) ? 0.5f * (std::fabs(-fConst17) / fConst19) : fConst19);
		fConst21 = ((1) ? ((1) ? -fConst19 : fConst19) : -(0.5f * (fConst17 / fConst19)));
		fConst22 = static_cast<float>((((fConst16 * (0.70710677f * fConst21 - 0.70710677f * fConst20)) < 0.0f) ? -1 : 1));
		fConst23 = 0.70710677f * fConst16;
		fConst24 = std::max<float>(1.1754944e-38f, fConst15 * std::max<float>(1.1754944e-38f, std::sqrt(0.25f * (mydsp_faustpower2_f(fConst20 * fConst22 - fConst23) + mydsp_faustpower2_f(fConst23 + fConst21 * fConst22)))));
		fConst25 = mydsp_faustpower2_f(std::min<float>(1.0f, fConst13 / fConst24));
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
		fHslider1 = static_cast<FAUSTFLOAT>(2.0f);
		fHslider2 = static_cast<FAUSTFLOAT>(73.0f);
		fHslider3 = static_cast<FAUSTFLOAT>(1.5f);
		fHslider4 = static_cast<FAUSTFLOAT>(5.0f);
		fHslider5 = static_cast<FAUSTFLOAT>(7.3e+02f);
		fHslider6 = static_cast<FAUSTFLOAT>(1.0f);
		fHslider7 = static_cast<FAUSTFLOAT>(1.09e+03f);
		fHslider8 = static_cast<FAUSTFLOAT>(0.55f);
		fHslider9 = static_cast<FAUSTFLOAT>(2.44e+03f);
		fHslider10 = static_cast<FAUSTFLOAT>(0.25f);
		fHslider11 = static_cast<FAUSTFLOAT>(0.4f);
		fHslider12 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider13 = static_cast<FAUSTFLOAT>(0.7f);
	}
	
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = faust_wrap_add(l0, 1)) {
			iVec0[l0] = 0;
		}
		for (int l3 = 0; l3 < 2; l3 = faust_wrap_add(l3, 1)) {
			fVec2[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = faust_wrap_add(l4, 1)) {
			fRec4[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = faust_wrap_add(l5, 1)) {
			iRec5[l5] = 0;
		}
		for (int l6 = 0; l6 < 2; l6 = faust_wrap_add(l6, 1)) {
			iRec3[l6] = 0;
		}
		for (int l7 = 0; l7 < 2; l7 = faust_wrap_add(l7, 1)) {
			fVec3[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = faust_wrap_add(l8, 1)) {
			fRec6[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = faust_wrap_add(l9, 1)) {
			fRec7[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = faust_wrap_add(l10, 1)) {
			fVec4[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = faust_wrap_add(l11, 1)) {
			fRec9[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = faust_wrap_add(l12, 1)) {
			iRec11[l12] = 0;
		}
		for (int l13 = 0; l13 < 2; l13 = faust_wrap_add(l13, 1)) {
			iRec10[l13] = 0;
		}
		for (int l14 = 0; l14 < 2; l14 = faust_wrap_add(l14, 1)) {
			fVec5[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = faust_wrap_add(l15, 1)) {
			fRec8[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = faust_wrap_add(l16, 1)) {
			fVec6[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = faust_wrap_add(l17, 1)) {
			fRec12[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = faust_wrap_add(l18, 1)) {
			fRec13[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = faust_wrap_add(l19, 1)) {
			fVec7[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = faust_wrap_add(l20, 1)) {
			fRec15[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = faust_wrap_add(l21, 1)) {
			iRec17[l21] = 0;
		}
		for (int l22 = 0; l22 < 2; l22 = faust_wrap_add(l22, 1)) {
			iRec16[l22] = 0;
		}
		for (int l23 = 0; l23 < 2; l23 = faust_wrap_add(l23, 1)) {
			fVec8[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = faust_wrap_add(l24, 1)) {
			fRec14[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = faust_wrap_add(l25, 1)) {
			fVec9[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = faust_wrap_add(l26, 1)) {
			fRec18[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = faust_wrap_add(l27, 1)) {
			fRec19[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = faust_wrap_add(l28, 1)) {
			fVec10[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = faust_wrap_add(l29, 1)) {
			fRec21[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = faust_wrap_add(l30, 1)) {
			iRec23[l30] = 0;
		}
		for (int l31 = 0; l31 < 2; l31 = faust_wrap_add(l31, 1)) {
			iRec22[l31] = 0;
		}
		for (int l32 = 0; l32 < 2; l32 = faust_wrap_add(l32, 1)) {
			fVec11[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = faust_wrap_add(l33, 1)) {
			fRec20[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = faust_wrap_add(l34, 1)) {
			fRec24[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = faust_wrap_add(l35, 1)) {
			fRec25[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = faust_wrap_add(l36, 1)) {
			fVec12[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = faust_wrap_add(l37, 1)) {
			fRec26[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = faust_wrap_add(l38, 1)) {
			fRec27[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = faust_wrap_add(l39, 1)) {
			fRec28[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = faust_wrap_add(l40, 1)) {
			fRec29[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = faust_wrap_add(l41, 1)) {
			fRec30[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = faust_wrap_add(l42, 1)) {
			iRec33[l42] = 0;
		}
		for (int l43 = 0; l43 < 2; l43 = faust_wrap_add(l43, 1)) {
			fRec31[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = faust_wrap_add(l44, 1)) {
			fRec32[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = faust_wrap_add(l45, 1)) {
			fRec34[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = faust_wrap_add(l46, 1)) {
			fRec35[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = faust_wrap_add(l47, 1)) {
			fVec13[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = faust_wrap_add(l48, 1)) {
			fRec36[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 2; l49 = faust_wrap_add(l49, 1)) {
			fRec0[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = faust_wrap_add(l50, 1)) {
			fRec1[l50] = 0.0f;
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
		ui_interface->openVerticalBox("cell2_pulsar");
		ui_interface->addHorizontalSlider("exciter", &fHslider1, FAUSTFLOAT(2.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider2, "unit", "Hz");
		ui_interface->addHorizontalSlider("f0", &fHslider2, FAUSTFLOAT(73.0f), FAUSTFLOAT(4e+01f), FAUSTFLOAT(2e+02f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider5, "unit", "Hz");
		ui_interface->addHorizontalSlider("formant1_freq", &fHslider5, FAUSTFLOAT(7.3e+02f), FAUSTFLOAT(1.5e+02f), FAUSTFLOAT(1.2e+03f), FAUSTFLOAT(0.1f));
		ui_interface->addHorizontalSlider("formant1_gain", &fHslider6, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider7, "unit", "Hz");
		ui_interface->addHorizontalSlider("formant2_freq", &fHslider7, FAUSTFLOAT(1.09e+03f), FAUSTFLOAT(4e+02f), FAUSTFLOAT(3e+03f), FAUSTFLOAT(0.1f));
		ui_interface->addHorizontalSlider("formant2_gain", &fHslider8, FAUSTFLOAT(0.55f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider9, "unit", "Hz");
		ui_interface->addHorizontalSlider("formant3_freq", &fHslider9, FAUSTFLOAT(2.44e+03f), FAUSTFLOAT(1e+03f), FAUSTFLOAT(4.2e+03f), FAUSTFLOAT(0.1f));
		ui_interface->addHorizontalSlider("formant3_gain", &fHslider10, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("gain", &fHslider13, FAUSTFLOAT(0.7f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("noiseMix", &fHslider12, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider0, "unit", "Hz");
		ui_interface->addHorizontalSlider("outLP", &fHslider0, FAUSTFLOAT(1.2e+03f), FAUSTFLOAT(3e+02f), FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("pulseWidth", &fHslider11, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.05f), FAUSTFLOAT(0.6f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("q", &fHslider4, FAUSTFLOAT(5.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(4e+01f), FAUSTFLOAT(0.01f));
		ui_interface->declare(&fHslider3, "unit", "s");
		ui_interface->addHorizontalSlider("smooth", &fHslider3, FAUSTFLOAT(1.5f), FAUSTFLOAT(0.01f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.01f));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0 = outputs[0];
		float fSlow0 = std::tan(std::max<float>(0.0f, std::min<float>(fConst1 * std::min<float>(static_cast<float>(fHslider0), fConst2), 1.5676547f)));
		float fSlow1 = fSlow0 + 1.4142135f;
		float fSlow2 = fSlow0 * std::min<float>(3.4028235e+38f, 1.0f / (fSlow0 * fSlow1 + 1.0f));
		float fSlow3 = 2.0f * fSlow2;
		float fSlow4 = static_cast<float>(fHslider1);
		int iSlow5 = fSlow4 < 0.5f;
		int iSlow6 = fSlow4 < 1.5f;
		float fSlow7 = static_cast<float>(fHslider2);
		float fSlow8 = ((0) ? 0.0f : std::exp(-(fConst3 / ((0) ? 1.0f : std::max<float>(static_cast<float>(fHslider3), 0.001f)))));
		float fSlow9 = std::max<float>(static_cast<float>(fHslider4), 0.1f);
		float fSlow10 = fConst4 / fSlow9;
		float fSlow11 = static_cast<float>(fHslider5);
		float fSlow12 = 0.69939834f * fSlow9;
		float fSlow13 = static_cast<float>(fHslider6);
		float fSlow14 = static_cast<float>(fHslider7);
		float fSlow15 = static_cast<float>(fHslider8);
		float fSlow16 = static_cast<float>(fHslider9);
		float fSlow17 = static_cast<float>(fHslider10);
		float fSlow18 = std::min<float>(0.6f, std::max<float>(0.05f, static_cast<float>(fHslider11)));
		float fSlow19 = std::min<float>(0.05f, 0.5f * fSlow18);
		float fSlow20 = fSlow19 - fSlow18;
		float fSlow21 = fSlow18 - fSlow19;
		float fSlow22 = 1.8725352e-07f / fSlow19;
		float fSlow23 = 3.1415927f / fSlow19;
		float fSlow24 = fConst32 * static_cast<float>(fHslider12);
		float fSlow25 = static_cast<float>(fHslider13);
		float fSlow26 = 2.0f * fSlow0;
		for (int i0 = 0; i0 < count; i0 = faust_wrap_add(i0, 1)) {
			iVec0[0] = 1;
			int iTemp0 = faust_wrap_sub(1, iVec0[1]);
			fVec2[0] = fSlow7;
			fRec4[0] = fSlow8 * (std::min<float>(3.4028235e+38f, fVec2[1] - fSlow7) + fRec4[1]);
			float fTemp1 = fConst3 * std::max<float>(3e+01f, fSlow7 + fRec4[0]);
			float fTemp2 = 1.0737418e+09f * (fTemp1 - std::rint(fTemp1));
			float fTemp3 = std::floor(fTemp2);
			int iTemp4 = faust_wrap_add(iRec5[1], static_cast<int>(16777216.0f * (fTemp2 - fTemp3)));
			iRec5[0] = ((iTemp0) ? 0 : iTemp4 & 16777215);
			iRec3[0] = ((iTemp0) ? 0 : (faust_wrap_add(faust_wrap_add(iRec3[1], static_cast<int>(fTemp3)), iTemp4 >> 24)) & 1073741823);
			float fTemp5 = static_cast<float>(iRec3[0] >> 6);
			float fTemp6 = 0.35f * ftbl0mydspSIG0[std::max<int>(0, std::min<int>(static_cast<int>(0.00390625f * fTemp5), 65535))];
			fVec3[0] = fSlow11;
			fRec6[0] = fSlow8 * (std::min<float>(3.4028235e+38f, fVec3[1] - fSlow11) + fRec6[1]);
			float fTemp7 = std::max<float>(1e+02f, fSlow11 + fRec6[0]);
			float fTemp8 = std::max<float>(fTemp7, 1.0f);
			fRec7[0] = fRec7[1] + fRec8[1];
			float fTemp9 = tanhf(fConst5 / std::max<float>(0.0005f, fSlow12 / fTemp8));
			float fTemp10 = mydsp_faustpower2_f(fTemp9);
			float fTemp11 = fTemp10 + (1.0f - fTemp10) * mydsp_faustpower2_f(std::sin(fConst1 * std::min<float>(fTemp7, fConst6)));
			float fTemp12 = mydsp_faustpower2_f(1.0f + fTemp9);
			float fTemp13 = std::min<float>(4.0f * (fTemp11 / fTemp12), 3.4028235e+38f);
			fVec4[0] = fSlow13;
			fRec9[0] = fSlow8 * (std::min<float>(3.4028235e+38f, fVec4[1] - fSlow13) + fRec9[1]);
			float fTemp14 = std::max<float>(0.0f, fSlow13 + fRec9[0]);
			float fTemp15 = std::min<float>(fConst7 * (fTemp12 * fTemp14 / fTemp11), 3.4028235e+38f);
			float fTemp16 = fConst3 * fTemp7;
			float fTemp17 = 1.0737418e+09f * (fTemp16 - std::rint(fTemp16));
			float fTemp18 = std::floor(fTemp17);
			int iTemp19 = faust_wrap_add(iRec11[1], static_cast<int>(16777216.0f * (fTemp17 - fTemp18)));
			iRec11[0] = ((iTemp0) ? 0 : iTemp19 & 16777215);
			iRec10[0] = ((iTemp0) ? 0 : (faust_wrap_add(faust_wrap_add(iRec10[1], static_cast<int>(fTemp18)), iTemp19 >> 24)) & 1073741823);
			float fTemp20 = ftbl0mydspSIG0[std::max<int>(0, std::min<int>(static_cast<int>(0.00390625f * static_cast<float>(iRec10[0] >> 6)), 65535))];
			fVec5[0] = fTemp20;
			float fTemp21 = 1.0f + std::min<float>(fTemp9 / fTemp11, 3.4028235e+38f);
			fRec8[0] = fRec8[1] + fTemp13 * (0.07f * fTemp15 * (fTemp20 + fVec5[1]) - (fRec7[1] + fRec8[1] * fTemp21));
			fVec6[0] = fSlow14;
			fRec12[0] = fSlow8 * (std::min<float>(3.4028235e+38f, fVec6[1] - fSlow14) + fRec12[1]);
			float fTemp22 = std::max<float>(3e+02f, fSlow14 + fRec12[0]);
			float fTemp23 = std::max<float>(fTemp22, 1.0f);
			fRec13[0] = fRec13[1] + fRec14[1];
			float fTemp24 = tanhf(fConst5 / std::max<float>(0.0005f, fSlow12 / fTemp23));
			float fTemp25 = mydsp_faustpower2_f(fTemp24);
			float fTemp26 = fTemp25 + (1.0f - fTemp25) * mydsp_faustpower2_f(std::sin(fConst1 * std::min<float>(fTemp22, fConst6)));
			float fTemp27 = mydsp_faustpower2_f(1.0f + fTemp24);
			float fTemp28 = std::min<float>(4.0f * (fTemp26 / fTemp27), 3.4028235e+38f);
			fVec7[0] = fSlow15;
			fRec15[0] = fSlow8 * (std::min<float>(3.4028235e+38f, fVec7[1] - fSlow15) + fRec15[1]);
			float fTemp29 = std::max<float>(0.0f, fSlow15 + fRec15[0]);
			float fTemp30 = std::min<float>(fConst7 * (fTemp27 * fTemp29 / fTemp26), 3.4028235e+38f);
			float fTemp31 = fConst3 * fTemp22;
			float fTemp32 = 1.0737418e+09f * (fTemp31 - std::rint(fTemp31));
			float fTemp33 = std::floor(fTemp32);
			int iTemp34 = faust_wrap_add(iRec17[1], static_cast<int>(16777216.0f * (fTemp32 - fTemp33)));
			iRec17[0] = ((iTemp0) ? 0 : iTemp34 & 16777215);
			iRec16[0] = ((iTemp0) ? 0 : (faust_wrap_add(faust_wrap_add(iRec16[1], static_cast<int>(fTemp33)), iTemp34 >> 24)) & 1073741823);
			float fTemp35 = ftbl0mydspSIG0[std::max<int>(0, std::min<int>(static_cast<int>(0.00390625f * static_cast<float>(iRec16[0] >> 6)), 65535))];
			fVec8[0] = fTemp35;
			float fTemp36 = 1.0f + std::min<float>(fTemp24 / fTemp26, 3.4028235e+38f);
			fRec14[0] = fRec14[1] + fTemp28 * (0.07f * fTemp30 * (fTemp35 + fVec8[1]) - (fRec13[1] + fRec14[1] * fTemp36));
			fVec9[0] = fSlow16;
			fRec18[0] = fSlow8 * (std::min<float>(3.4028235e+38f, fVec9[1] - fSlow16) + fRec18[1]);
			float fTemp37 = std::max<float>(8e+02f, fSlow16 + fRec18[0]);
			float fTemp38 = std::max<float>(fTemp37, 1.0f);
			fRec19[0] = fRec19[1] + fRec20[1];
			float fTemp39 = tanhf(fConst5 / std::max<float>(0.0005f, fSlow12 / fTemp38));
			float fTemp40 = mydsp_faustpower2_f(fTemp39);
			float fTemp41 = fTemp40 + (1.0f - fTemp40) * mydsp_faustpower2_f(std::sin(fConst1 * std::min<float>(fTemp37, fConst6)));
			float fTemp42 = mydsp_faustpower2_f(1.0f + fTemp39);
			float fTemp43 = std::min<float>(4.0f * (fTemp41 / fTemp42), 3.4028235e+38f);
			fVec10[0] = fSlow17;
			fRec21[0] = fSlow8 * (std::min<float>(3.4028235e+38f, fVec10[1] - fSlow17) + fRec21[1]);
			float fTemp44 = std::max<float>(0.0f, fSlow17 + fRec21[0]);
			float fTemp45 = std::min<float>(fConst7 * (fTemp42 * fTemp44 / fTemp41), 3.4028235e+38f);
			float fTemp46 = fConst3 * fTemp37;
			float fTemp47 = 1.0737418e+09f * (fTemp46 - std::rint(fTemp46));
			float fTemp48 = std::floor(fTemp47);
			int iTemp49 = faust_wrap_add(iRec23[1], static_cast<int>(16777216.0f * (fTemp47 - fTemp48)));
			iRec23[0] = ((iTemp0) ? 0 : iTemp49 & 16777215);
			iRec22[0] = ((iTemp0) ? 0 : (faust_wrap_add(faust_wrap_add(iRec22[1], static_cast<int>(fTemp48)), iTemp49 >> 24)) & 1073741823);
			float fTemp50 = ftbl0mydspSIG0[std::max<int>(0, std::min<int>(static_cast<int>(0.00390625f * static_cast<float>(iRec22[0] >> 6)), 65535))];
			fVec11[0] = fTemp50;
			float fTemp51 = 1.0f + std::min<float>(fTemp39 / fTemp41, 3.4028235e+38f);
			fRec20[0] = fRec20[1] + fTemp43 * (0.07f * fTemp45 * (fTemp50 + fVec11[1]) - (fRec19[1] + fRec20[1] * fTemp51));
			float fTemp52 = 5.9604645e-08f * fTemp5;
			float fTemp53 = 1.0f + fTemp52;
			float fTemp54 = 0.225f * (fTemp6 + fTemp14 * fTemp20 + fTemp29 * fTemp35 + fTemp44 * fTemp50) * (1.0f - std::cos(2.4967136e-07f * fTemp5) + static_cast<float>((0.6666667f * fTemp53) < 1.0f) * (1.0f - std::cos(4.1887903f * fTemp53))) - fRec24[1];
			fRec24[0] = fRec24[1] + fConst10 * fTemp54;
			fRec25[0] = fRec25[1] + fRec26[1];
			float fTemp55 = static_cast<float>((fTemp52 >= fSlow19) * (fTemp52 <= fSlow21)) + 0.5f * (static_cast<float>(fTemp52 < fSlow19) * (1.0f - std::cos(fSlow22 * fTemp5)) + static_cast<float>((fTemp52 > fSlow21) * (fTemp52 < fSlow18)) * (1.0f - std::cos(fSlow23 * (fSlow18 - fTemp52))));
			fVec12[0] = fSlow20 + fTemp55;
			float fTemp56 = fSlow20 + fTemp55 + fVec12[1];
			fRec26[0] = fRec26[1] + fTemp13 * (fTemp15 * fTemp56 - (fRec25[1] + fTemp21 * fRec26[1]));
			fRec27[0] = fRec27[1] + fRec28[1];
			fRec28[0] = fRec28[1] + fTemp28 * (fTemp30 * fTemp56 - (fRec27[1] + fTemp36 * fRec28[1]));
			fRec29[0] = fRec29[1] + fRec30[1];
			fRec30[0] = fRec30[1] + fTemp43 * (fTemp45 * fTemp56 - (fRec29[1] + fTemp51 * fRec30[1]));
			iRec33[0] = faust_wrap_add(12345, faust_wrap_mul(1103515245, iRec33[1]));
			float fTemp57 = fConst37 * static_cast<float>(iRec33[0]) - (fConst35 * fRec31[1] + fRec32[1]);
			fRec31[0] = fRec31[1] + fConst36 * fTemp57;
			float fTemp58 = fRec31[1] + fConst38 * fTemp57;
			fRec32[0] = fRec32[1] + fConst33 * fTemp58;
			float fTemp59 = fConst27 * (fRec32[1] + fConst34 * fTemp58) - (fConst30 * fRec34[1] + fRec35[1]);
			fRec34[0] = fRec34[1] + fConst39 * fTemp59;
			fRec35[0] = fRec35[1] + fConst29 * (fRec34[1] + fConst40 * fTemp59);
			fVec13[0] = fSlow25;
			fRec36[0] = fSlow8 * (std::min<float>(3.4028235e+38f, fVec13[1] - fSlow25) + fRec36[1]);
			float fTemp60 = (((iSlow5) ? fSlow10 * (fTemp8 * fRec26[0] + fTemp23 * fRec28[0] + fTemp38 * fRec30[0]) : ((iSlow6) ? fConst9 * fTemp54 : fTemp6 + fSlow10 * (fTemp8 * fRec8[0] + fTemp23 * fRec14[0] + fTemp38 * fRec20[0]))) + fSlow24 * fTemp59) * std::max<float>(0.0f, fSlow25 + fRec36[0]) - (fSlow1 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fSlow3 * fTemp60;
			float fTemp61 = fRec0[1] + fSlow2 * fTemp60;
			fRec1[0] = fRec1[1] + fSlow26 * fTemp61;
			output0[i0] = static_cast<FAUSTFLOAT>(fRec1[1] + fSlow0 * fTemp61);
			iVec0[1] = iVec0[0];
			fVec2[1] = fVec2[0];
			fRec4[1] = fRec4[0];
			iRec5[1] = iRec5[0];
			iRec3[1] = iRec3[0];
			fVec3[1] = fVec3[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			fVec4[1] = fVec4[0];
			fRec9[1] = fRec9[0];
			iRec11[1] = iRec11[0];
			iRec10[1] = iRec10[0];
			fVec5[1] = fVec5[0];
			fRec8[1] = fRec8[0];
			fVec6[1] = fVec6[0];
			fRec12[1] = fRec12[0];
			fRec13[1] = fRec13[0];
			fVec7[1] = fVec7[0];
			fRec15[1] = fRec15[0];
			iRec17[1] = iRec17[0];
			iRec16[1] = iRec16[0];
			fVec8[1] = fVec8[0];
			fRec14[1] = fRec14[0];
			fVec9[1] = fVec9[0];
			fRec18[1] = fRec18[0];
			fRec19[1] = fRec19[0];
			fVec10[1] = fVec10[0];
			fRec21[1] = fRec21[0];
			iRec23[1] = iRec23[0];
			iRec22[1] = iRec22[0];
			fVec11[1] = fVec11[0];
			fRec20[1] = fRec20[0];
			fRec24[1] = fRec24[0];
			fRec25[1] = fRec25[0];
			fVec12[1] = fVec12[0];
			fRec26[1] = fRec26[0];
			fRec27[1] = fRec27[0];
			fRec28[1] = fRec28[0];
			fRec29[1] = fRec29[0];
			fRec30[1] = fRec30[0];
			iRec33[1] = iRec33[0];
			fRec31[1] = fRec31[0];
			fRec32[1] = fRec32[0];
			fRec34[1] = fRec34[0];
			fRec35[1] = fRec35[0];
			fVec13[1] = fVec13[0];
			fRec36[1] = fRec36[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}

};

#endif
