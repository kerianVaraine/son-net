/* ------------------------------------------------------------
author: "son-net"
name: "wifi_additive"
version: "0.3"
Code generated with Faust 2.95.5 (https://faust.grame.fr)
Compilation options: -lang cpp -fpga-mem-th 4 -ct 1 -cn WifiAdditiveDsp -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0
------------------------------------------------------------ */

#ifndef  __WifiAdditiveDsp_H__
#define  __WifiAdditiveDsp_H__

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
#define FAUSTCLASS WifiAdditiveDsp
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

class WifiAdditiveDspSIG0 {
	
  private:
	
	int iVec1[2];
	int iRec2[2];
	int fSampleRate;
	
  public:
	
	int getNumInputsWifiAdditiveDspSIG0() {
		return 0;
	}
	int getNumOutputsWifiAdditiveDspSIG0() {
		return 1;
	}
	
	void instanceInitWifiAdditiveDspSIG0(int sample_rate) {
		fSampleRate = sample_rate;
		for (int l1 = 0; l1 < 2; l1 = faust_wrap_add(l1, 1)) {
			iVec1[l1] = 0;
		}
		for (int l2 = 0; l2 < 2; l2 = faust_wrap_add(l2, 1)) {
			iRec2[l2] = 0;
		}
	}
	
	void fillWifiAdditiveDspSIG0(int count, float* table) {
		for (int i1 = 0; i1 < count; i1 = faust_wrap_add(i1, 1)) {
			iVec1[0] = 1;
			iRec2[0] = (faust_wrap_add(iVec1[1], iRec2[1])) % 65536;
			table[i1] = std::cos(9.58738e-05f * static_cast<float>(iRec2[0]));
			iVec1[1] = iVec1[0];
			iRec2[1] = iRec2[0];
		}
	}

};

static WifiAdditiveDspSIG0* newWifiAdditiveDspSIG0() { return (WifiAdditiveDspSIG0*)new WifiAdditiveDspSIG0(); }
static void deleteWifiAdditiveDspSIG0(WifiAdditiveDspSIG0* dsp) { delete dsp; }

class WifiAdditiveDspSIG1 {
	
  private:
	
	int iVec3[2];
	int iRec6[2];
	int fSampleRate;
	
  public:
	
	int getNumInputsWifiAdditiveDspSIG1() {
		return 0;
	}
	int getNumOutputsWifiAdditiveDspSIG1() {
		return 1;
	}
	
	void instanceInitWifiAdditiveDspSIG1(int sample_rate) {
		fSampleRate = sample_rate;
		for (int l7 = 0; l7 < 2; l7 = faust_wrap_add(l7, 1)) {
			iVec3[l7] = 0;
		}
		for (int l8 = 0; l8 < 2; l8 = faust_wrap_add(l8, 1)) {
			iRec6[l8] = 0;
		}
	}
	
	void fillWifiAdditiveDspSIG1(int count, float* table) {
		for (int i2 = 0; i2 < count; i2 = faust_wrap_add(i2, 1)) {
			iVec3[0] = 1;
			iRec6[0] = (faust_wrap_add(iVec3[1], iRec6[1])) % 65536;
			table[i2] = std::sin(9.58738e-05f * static_cast<float>(iRec6[0]));
			iVec3[1] = iVec3[0];
			iRec6[1] = iRec6[0];
		}
	}

};

static WifiAdditiveDspSIG1* newWifiAdditiveDspSIG1() { return (WifiAdditiveDspSIG1*)new WifiAdditiveDspSIG1(); }
static void deleteWifiAdditiveDspSIG1(WifiAdditiveDspSIG1* dsp) { delete dsp; }

static float ftbl0WifiAdditiveDspSIG0[65536];
static float ftbl1WifiAdditiveDspSIG1[65536];
static float WifiAdditiveDsp_faustpower2_f(float value_f) {
	return value_f * value_f;
}

class WifiAdditiveDsp : public dsp {
	
 private:
	
	FAUSTFLOAT fHslider0;
	int iVec0[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	FAUSTFLOAT fHslider1;
	float fConst2;
	FAUSTFLOAT fHslider2;
	float fConst3;
	FAUSTFLOAT fHslider3;
	float fVec2[2];
	FAUSTFLOAT fHslider4;
	float fRec4[2];
	int iRec5[2];
	int iRec3[2];
	FAUSTFLOAT fHslider5;
	float fVec4[2];
	float fRec7[2];
	FAUSTFLOAT fHslider6;
	float fVec5[2];
	float fRec9[2];
	int iRec10[2];
	int iRec8[2];
	FAUSTFLOAT fHslider7;
	float fVec6[2];
	float fRec11[2];
	FAUSTFLOAT fHslider8;
	float fVec7[2];
	float fRec13[2];
	int iRec14[2];
	int iRec12[2];
	FAUSTFLOAT fHslider9;
	float fVec8[2];
	float fRec15[2];
	FAUSTFLOAT fHslider10;
	float fVec9[2];
	float fRec17[2];
	int iRec18[2];
	int iRec16[2];
	FAUSTFLOAT fHslider11;
	float fVec10[2];
	float fRec19[2];
	FAUSTFLOAT fHslider12;
	float fVec11[2];
	float fRec21[2];
	int iRec22[2];
	int iRec20[2];
	FAUSTFLOAT fHslider13;
	float fVec12[2];
	float fRec23[2];
	FAUSTFLOAT fHslider14;
	float fVec13[2];
	float fRec25[2];
	int iRec26[2];
	int iRec24[2];
	FAUSTFLOAT fHslider15;
	float fVec14[2];
	float fRec27[2];
	FAUSTFLOAT fHslider16;
	float fVec15[2];
	float fRec29[2];
	int iRec30[2];
	int iRec28[2];
	FAUSTFLOAT fHslider17;
	float fVec16[2];
	float fRec31[2];
	FAUSTFLOAT fHslider18;
	float fVec17[2];
	float fRec33[2];
	int iRec34[2];
	int iRec32[2];
	FAUSTFLOAT fHslider19;
	float fVec18[2];
	float fRec35[2];
	FAUSTFLOAT fHslider20;
	float fVec19[2];
	float fRec37[2];
	int iRec38[2];
	int iRec36[2];
	FAUSTFLOAT fHslider21;
	float fVec20[2];
	float fRec39[2];
	FAUSTFLOAT fHslider22;
	float fVec21[2];
	float fRec41[2];
	int iRec42[2];
	int iRec40[2];
	FAUSTFLOAT fHslider23;
	float fVec22[2];
	float fRec43[2];
	FAUSTFLOAT fHslider24;
	float fVec23[2];
	float fRec45[2];
	int iRec46[2];
	int iRec44[2];
	FAUSTFLOAT fHslider25;
	float fVec24[2];
	float fRec47[2];
	FAUSTFLOAT fHslider26;
	float fVec25[2];
	float fRec49[2];
	int iRec50[2];
	int iRec48[2];
	FAUSTFLOAT fHslider27;
	float fVec26[2];
	float fRec51[2];
	FAUSTFLOAT fHslider28;
	float fVec27[2];
	float fRec53[2];
	int iRec54[2];
	int iRec52[2];
	FAUSTFLOAT fHslider29;
	float fVec28[2];
	float fRec55[2];
	FAUSTFLOAT fHslider30;
	float fVec29[2];
	float fRec57[2];
	int iRec58[2];
	int iRec56[2];
	FAUSTFLOAT fHslider31;
	float fVec30[2];
	float fRec59[2];
	FAUSTFLOAT fHslider32;
	float fVec31[2];
	float fRec61[2];
	int iRec62[2];
	int iRec60[2];
	FAUSTFLOAT fHslider33;
	float fVec32[2];
	float fRec63[2];
	FAUSTFLOAT fHslider34;
	float fVec33[2];
	float fRec65[2];
	int iRec66[2];
	int iRec64[2];
	FAUSTFLOAT fHslider35;
	float fVec34[2];
	float fRec67[2];
	FAUSTFLOAT fHslider36;
	float fVec35[2];
	float fRec69[2];
	int iRec70[2];
	int iRec68[2];
	FAUSTFLOAT fHslider37;
	float fVec36[2];
	float fRec71[2];
	FAUSTFLOAT fHslider38;
	float fVec37[2];
	float fRec73[2];
	int iRec74[2];
	int iRec72[2];
	FAUSTFLOAT fHslider39;
	float fVec38[2];
	float fRec75[2];
	FAUSTFLOAT fHslider40;
	float fVec39[2];
	float fRec77[2];
	int iRec78[2];
	int iRec76[2];
	FAUSTFLOAT fHslider41;
	float fVec40[2];
	float fRec79[2];
	FAUSTFLOAT fHslider42;
	float fVec41[2];
	float fRec81[2];
	int iRec82[2];
	int iRec80[2];
	FAUSTFLOAT fHslider43;
	float fVec42[2];
	float fRec83[2];
	FAUSTFLOAT fHslider44;
	float fVec43[2];
	float fRec85[2];
	int iRec86[2];
	int iRec84[2];
	FAUSTFLOAT fHslider45;
	float fVec44[2];
	float fRec87[2];
	FAUSTFLOAT fHslider46;
	float fVec45[2];
	float fRec89[2];
	int iRec90[2];
	int iRec88[2];
	FAUSTFLOAT fHslider47;
	float fVec46[2];
	float fRec91[2];
	FAUSTFLOAT fHslider48;
	float fVec47[2];
	float fRec93[2];
	int iRec94[2];
	int iRec92[2];
	FAUSTFLOAT fHslider49;
	float fVec48[2];
	float fRec95[2];
	FAUSTFLOAT fHslider50;
	float fVec49[2];
	float fRec97[2];
	int iRec98[2];
	int iRec96[2];
	FAUSTFLOAT fHslider51;
	float fVec50[2];
	float fRec99[2];
	FAUSTFLOAT fHslider52;
	float fVec51[2];
	float fRec101[2];
	int iRec102[2];
	int iRec100[2];
	FAUSTFLOAT fHslider53;
	float fVec52[2];
	float fRec103[2];
	FAUSTFLOAT fHslider54;
	float fVec53[2];
	float fRec105[2];
	int iRec106[2];
	int iRec104[2];
	FAUSTFLOAT fHslider55;
	float fVec54[2];
	float fRec107[2];
	FAUSTFLOAT fHslider56;
	float fVec55[2];
	float fRec109[2];
	int iRec110[2];
	int iRec108[2];
	FAUSTFLOAT fHslider57;
	float fVec56[2];
	float fRec111[2];
	FAUSTFLOAT fHslider58;
	float fVec57[2];
	float fRec113[2];
	int iRec114[2];
	int iRec112[2];
	FAUSTFLOAT fHslider59;
	float fVec58[2];
	float fRec115[2];
	FAUSTFLOAT fHslider60;
	float fVec59[2];
	float fRec117[2];
	int iRec118[2];
	int iRec116[2];
	FAUSTFLOAT fHslider61;
	float fVec60[2];
	float fRec119[2];
	FAUSTFLOAT fHslider62;
	float fVec61[2];
	float fRec121[2];
	int iRec122[2];
	int iRec120[2];
	FAUSTFLOAT fHslider63;
	float fVec62[2];
	float fRec123[2];
	FAUSTFLOAT fHslider64;
	float fVec63[2];
	float fRec125[2];
	int iRec126[2];
	int iRec124[2];
	FAUSTFLOAT fHslider65;
	float fVec64[2];
	float fRec127[2];
	FAUSTFLOAT fHslider66;
	float fVec65[2];
	float fRec129[2];
	int iRec130[2];
	int iRec128[2];
	FAUSTFLOAT fHslider67;
	float fVec66[2];
	float fRec131[2];
	FAUSTFLOAT fHslider68;
	float fRec0[2];
	float fRec1[2];
	
 public:
	WifiAdditiveDsp() {
	}
	
	WifiAdditiveDsp(const WifiAdditiveDsp&) = default;
	
	virtual ~WifiAdditiveDsp() = default;
	
	WifiAdditiveDsp& operator=(const WifiAdditiveDsp&) = default;
	
	void metadata(Meta* m) { 
		m->declare("author", "son-net");
		m->declare("basics.lib/name", "Faust Basic Element Library");
		m->declare("basics.lib/version", "1.23.10");
		m->declare("compile_options", "-lang cpp -fpga-mem-th 4 -ct 1 -cn WifiAdditiveDsp -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0");
		m->declare("description", "WiFi additive spectral chord for the Faust engine: 32 smoothed sine partials with quadratic golden-ratio phase spread (os.oscp), per-partial freq/gain smoothed by one-pole si.smooth with tau=smooth seconds, equal-power auto-normalization norm = min(headroom*levelTrim / sqrt(sum(g_i^2)+eps), maxAutoNorm) * manual norm override, 2nd-order post lowpass (brightness, default 12 kHz ~ off) and gain. Mono out. Partial amplitudes/freqs come from Mapper.partialTargets unchanged.");
		m->declare("filename", "wifi_additive.dsp");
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
		m->declare("name", "wifi_additive");
		m->declare("oscillators.lib/name", "Faust Oscillator Library");
		m->declare("oscillators.lib/version", "1.9.6");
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
		WifiAdditiveDspSIG0* sig0 = newWifiAdditiveDspSIG0();
		sig0->instanceInitWifiAdditiveDspSIG0(sample_rate);
		sig0->fillWifiAdditiveDspSIG0(65536, ftbl0WifiAdditiveDspSIG0);
		WifiAdditiveDspSIG1* sig1 = newWifiAdditiveDspSIG1();
		sig1->instanceInitWifiAdditiveDspSIG1(sample_rate);
		sig1->fillWifiAdditiveDspSIG1(65536, ftbl1WifiAdditiveDspSIG1);
		deleteWifiAdditiveDspSIG0(sig0);
		deleteWifiAdditiveDspSIG1(sig1);
	}
	
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(5e+01f, static_cast<float>(fSampleRate)));
		fConst1 = 3.1415927f / fConst0;
		fConst2 = 0.45f * fConst0;
		fConst3 = 1.0f / fConst0;
	}
	
	virtual void instanceResetUserInterface() {
		fHslider0 = static_cast<FAUSTFLOAT>(1.0f);
		fHslider1 = static_cast<FAUSTFLOAT>(1.2e+04f);
		fHslider2 = static_cast<FAUSTFLOAT>(1.0f);
		fHslider3 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider4 = static_cast<FAUSTFLOAT>(3.0f);
		fHslider5 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider6 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider7 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider8 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider9 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider10 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider11 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider12 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider13 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider14 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider15 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider16 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider17 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider18 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider19 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider20 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider21 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider22 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider23 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider24 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider25 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider26 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider27 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider28 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider29 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider30 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider31 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider32 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider33 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider34 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider35 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider36 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider37 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider38 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider39 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider40 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider41 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider42 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider43 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider44 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider45 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider46 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider47 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider48 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider49 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider50 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider51 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider52 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider53 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider54 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider55 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider56 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider57 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider58 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider59 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider60 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider61 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider62 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider63 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider64 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider65 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider66 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider67 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider68 = static_cast<FAUSTFLOAT>(0.5f);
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
		for (int l9 = 0; l9 < 2; l9 = faust_wrap_add(l9, 1)) {
			fVec4[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = faust_wrap_add(l10, 1)) {
			fRec7[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = faust_wrap_add(l11, 1)) {
			fVec5[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = faust_wrap_add(l12, 1)) {
			fRec9[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = faust_wrap_add(l13, 1)) {
			iRec10[l13] = 0;
		}
		for (int l14 = 0; l14 < 2; l14 = faust_wrap_add(l14, 1)) {
			iRec8[l14] = 0;
		}
		for (int l15 = 0; l15 < 2; l15 = faust_wrap_add(l15, 1)) {
			fVec6[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = faust_wrap_add(l16, 1)) {
			fRec11[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = faust_wrap_add(l17, 1)) {
			fVec7[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = faust_wrap_add(l18, 1)) {
			fRec13[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = faust_wrap_add(l19, 1)) {
			iRec14[l19] = 0;
		}
		for (int l20 = 0; l20 < 2; l20 = faust_wrap_add(l20, 1)) {
			iRec12[l20] = 0;
		}
		for (int l21 = 0; l21 < 2; l21 = faust_wrap_add(l21, 1)) {
			fVec8[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = faust_wrap_add(l22, 1)) {
			fRec15[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = faust_wrap_add(l23, 1)) {
			fVec9[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = faust_wrap_add(l24, 1)) {
			fRec17[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = faust_wrap_add(l25, 1)) {
			iRec18[l25] = 0;
		}
		for (int l26 = 0; l26 < 2; l26 = faust_wrap_add(l26, 1)) {
			iRec16[l26] = 0;
		}
		for (int l27 = 0; l27 < 2; l27 = faust_wrap_add(l27, 1)) {
			fVec10[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = faust_wrap_add(l28, 1)) {
			fRec19[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = faust_wrap_add(l29, 1)) {
			fVec11[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = faust_wrap_add(l30, 1)) {
			fRec21[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = faust_wrap_add(l31, 1)) {
			iRec22[l31] = 0;
		}
		for (int l32 = 0; l32 < 2; l32 = faust_wrap_add(l32, 1)) {
			iRec20[l32] = 0;
		}
		for (int l33 = 0; l33 < 2; l33 = faust_wrap_add(l33, 1)) {
			fVec12[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = faust_wrap_add(l34, 1)) {
			fRec23[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = faust_wrap_add(l35, 1)) {
			fVec13[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = faust_wrap_add(l36, 1)) {
			fRec25[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = faust_wrap_add(l37, 1)) {
			iRec26[l37] = 0;
		}
		for (int l38 = 0; l38 < 2; l38 = faust_wrap_add(l38, 1)) {
			iRec24[l38] = 0;
		}
		for (int l39 = 0; l39 < 2; l39 = faust_wrap_add(l39, 1)) {
			fVec14[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = faust_wrap_add(l40, 1)) {
			fRec27[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = faust_wrap_add(l41, 1)) {
			fVec15[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = faust_wrap_add(l42, 1)) {
			fRec29[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = faust_wrap_add(l43, 1)) {
			iRec30[l43] = 0;
		}
		for (int l44 = 0; l44 < 2; l44 = faust_wrap_add(l44, 1)) {
			iRec28[l44] = 0;
		}
		for (int l45 = 0; l45 < 2; l45 = faust_wrap_add(l45, 1)) {
			fVec16[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = faust_wrap_add(l46, 1)) {
			fRec31[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = faust_wrap_add(l47, 1)) {
			fVec17[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = faust_wrap_add(l48, 1)) {
			fRec33[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 2; l49 = faust_wrap_add(l49, 1)) {
			iRec34[l49] = 0;
		}
		for (int l50 = 0; l50 < 2; l50 = faust_wrap_add(l50, 1)) {
			iRec32[l50] = 0;
		}
		for (int l51 = 0; l51 < 2; l51 = faust_wrap_add(l51, 1)) {
			fVec18[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = faust_wrap_add(l52, 1)) {
			fRec35[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 2; l53 = faust_wrap_add(l53, 1)) {
			fVec19[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 2; l54 = faust_wrap_add(l54, 1)) {
			fRec37[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 2; l55 = faust_wrap_add(l55, 1)) {
			iRec38[l55] = 0;
		}
		for (int l56 = 0; l56 < 2; l56 = faust_wrap_add(l56, 1)) {
			iRec36[l56] = 0;
		}
		for (int l57 = 0; l57 < 2; l57 = faust_wrap_add(l57, 1)) {
			fVec20[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 2; l58 = faust_wrap_add(l58, 1)) {
			fRec39[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 2; l59 = faust_wrap_add(l59, 1)) {
			fVec21[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 2; l60 = faust_wrap_add(l60, 1)) {
			fRec41[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 2; l61 = faust_wrap_add(l61, 1)) {
			iRec42[l61] = 0;
		}
		for (int l62 = 0; l62 < 2; l62 = faust_wrap_add(l62, 1)) {
			iRec40[l62] = 0;
		}
		for (int l63 = 0; l63 < 2; l63 = faust_wrap_add(l63, 1)) {
			fVec22[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 2; l64 = faust_wrap_add(l64, 1)) {
			fRec43[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 2; l65 = faust_wrap_add(l65, 1)) {
			fVec23[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 2; l66 = faust_wrap_add(l66, 1)) {
			fRec45[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 2; l67 = faust_wrap_add(l67, 1)) {
			iRec46[l67] = 0;
		}
		for (int l68 = 0; l68 < 2; l68 = faust_wrap_add(l68, 1)) {
			iRec44[l68] = 0;
		}
		for (int l69 = 0; l69 < 2; l69 = faust_wrap_add(l69, 1)) {
			fVec24[l69] = 0.0f;
		}
		for (int l70 = 0; l70 < 2; l70 = faust_wrap_add(l70, 1)) {
			fRec47[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 2; l71 = faust_wrap_add(l71, 1)) {
			fVec25[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 2; l72 = faust_wrap_add(l72, 1)) {
			fRec49[l72] = 0.0f;
		}
		for (int l73 = 0; l73 < 2; l73 = faust_wrap_add(l73, 1)) {
			iRec50[l73] = 0;
		}
		for (int l74 = 0; l74 < 2; l74 = faust_wrap_add(l74, 1)) {
			iRec48[l74] = 0;
		}
		for (int l75 = 0; l75 < 2; l75 = faust_wrap_add(l75, 1)) {
			fVec26[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 2; l76 = faust_wrap_add(l76, 1)) {
			fRec51[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 2; l77 = faust_wrap_add(l77, 1)) {
			fVec27[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 2; l78 = faust_wrap_add(l78, 1)) {
			fRec53[l78] = 0.0f;
		}
		for (int l79 = 0; l79 < 2; l79 = faust_wrap_add(l79, 1)) {
			iRec54[l79] = 0;
		}
		for (int l80 = 0; l80 < 2; l80 = faust_wrap_add(l80, 1)) {
			iRec52[l80] = 0;
		}
		for (int l81 = 0; l81 < 2; l81 = faust_wrap_add(l81, 1)) {
			fVec28[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 2; l82 = faust_wrap_add(l82, 1)) {
			fRec55[l82] = 0.0f;
		}
		for (int l83 = 0; l83 < 2; l83 = faust_wrap_add(l83, 1)) {
			fVec29[l83] = 0.0f;
		}
		for (int l84 = 0; l84 < 2; l84 = faust_wrap_add(l84, 1)) {
			fRec57[l84] = 0.0f;
		}
		for (int l85 = 0; l85 < 2; l85 = faust_wrap_add(l85, 1)) {
			iRec58[l85] = 0;
		}
		for (int l86 = 0; l86 < 2; l86 = faust_wrap_add(l86, 1)) {
			iRec56[l86] = 0;
		}
		for (int l87 = 0; l87 < 2; l87 = faust_wrap_add(l87, 1)) {
			fVec30[l87] = 0.0f;
		}
		for (int l88 = 0; l88 < 2; l88 = faust_wrap_add(l88, 1)) {
			fRec59[l88] = 0.0f;
		}
		for (int l89 = 0; l89 < 2; l89 = faust_wrap_add(l89, 1)) {
			fVec31[l89] = 0.0f;
		}
		for (int l90 = 0; l90 < 2; l90 = faust_wrap_add(l90, 1)) {
			fRec61[l90] = 0.0f;
		}
		for (int l91 = 0; l91 < 2; l91 = faust_wrap_add(l91, 1)) {
			iRec62[l91] = 0;
		}
		for (int l92 = 0; l92 < 2; l92 = faust_wrap_add(l92, 1)) {
			iRec60[l92] = 0;
		}
		for (int l93 = 0; l93 < 2; l93 = faust_wrap_add(l93, 1)) {
			fVec32[l93] = 0.0f;
		}
		for (int l94 = 0; l94 < 2; l94 = faust_wrap_add(l94, 1)) {
			fRec63[l94] = 0.0f;
		}
		for (int l95 = 0; l95 < 2; l95 = faust_wrap_add(l95, 1)) {
			fVec33[l95] = 0.0f;
		}
		for (int l96 = 0; l96 < 2; l96 = faust_wrap_add(l96, 1)) {
			fRec65[l96] = 0.0f;
		}
		for (int l97 = 0; l97 < 2; l97 = faust_wrap_add(l97, 1)) {
			iRec66[l97] = 0;
		}
		for (int l98 = 0; l98 < 2; l98 = faust_wrap_add(l98, 1)) {
			iRec64[l98] = 0;
		}
		for (int l99 = 0; l99 < 2; l99 = faust_wrap_add(l99, 1)) {
			fVec34[l99] = 0.0f;
		}
		for (int l100 = 0; l100 < 2; l100 = faust_wrap_add(l100, 1)) {
			fRec67[l100] = 0.0f;
		}
		for (int l101 = 0; l101 < 2; l101 = faust_wrap_add(l101, 1)) {
			fVec35[l101] = 0.0f;
		}
		for (int l102 = 0; l102 < 2; l102 = faust_wrap_add(l102, 1)) {
			fRec69[l102] = 0.0f;
		}
		for (int l103 = 0; l103 < 2; l103 = faust_wrap_add(l103, 1)) {
			iRec70[l103] = 0;
		}
		for (int l104 = 0; l104 < 2; l104 = faust_wrap_add(l104, 1)) {
			iRec68[l104] = 0;
		}
		for (int l105 = 0; l105 < 2; l105 = faust_wrap_add(l105, 1)) {
			fVec36[l105] = 0.0f;
		}
		for (int l106 = 0; l106 < 2; l106 = faust_wrap_add(l106, 1)) {
			fRec71[l106] = 0.0f;
		}
		for (int l107 = 0; l107 < 2; l107 = faust_wrap_add(l107, 1)) {
			fVec37[l107] = 0.0f;
		}
		for (int l108 = 0; l108 < 2; l108 = faust_wrap_add(l108, 1)) {
			fRec73[l108] = 0.0f;
		}
		for (int l109 = 0; l109 < 2; l109 = faust_wrap_add(l109, 1)) {
			iRec74[l109] = 0;
		}
		for (int l110 = 0; l110 < 2; l110 = faust_wrap_add(l110, 1)) {
			iRec72[l110] = 0;
		}
		for (int l111 = 0; l111 < 2; l111 = faust_wrap_add(l111, 1)) {
			fVec38[l111] = 0.0f;
		}
		for (int l112 = 0; l112 < 2; l112 = faust_wrap_add(l112, 1)) {
			fRec75[l112] = 0.0f;
		}
		for (int l113 = 0; l113 < 2; l113 = faust_wrap_add(l113, 1)) {
			fVec39[l113] = 0.0f;
		}
		for (int l114 = 0; l114 < 2; l114 = faust_wrap_add(l114, 1)) {
			fRec77[l114] = 0.0f;
		}
		for (int l115 = 0; l115 < 2; l115 = faust_wrap_add(l115, 1)) {
			iRec78[l115] = 0;
		}
		for (int l116 = 0; l116 < 2; l116 = faust_wrap_add(l116, 1)) {
			iRec76[l116] = 0;
		}
		for (int l117 = 0; l117 < 2; l117 = faust_wrap_add(l117, 1)) {
			fVec40[l117] = 0.0f;
		}
		for (int l118 = 0; l118 < 2; l118 = faust_wrap_add(l118, 1)) {
			fRec79[l118] = 0.0f;
		}
		for (int l119 = 0; l119 < 2; l119 = faust_wrap_add(l119, 1)) {
			fVec41[l119] = 0.0f;
		}
		for (int l120 = 0; l120 < 2; l120 = faust_wrap_add(l120, 1)) {
			fRec81[l120] = 0.0f;
		}
		for (int l121 = 0; l121 < 2; l121 = faust_wrap_add(l121, 1)) {
			iRec82[l121] = 0;
		}
		for (int l122 = 0; l122 < 2; l122 = faust_wrap_add(l122, 1)) {
			iRec80[l122] = 0;
		}
		for (int l123 = 0; l123 < 2; l123 = faust_wrap_add(l123, 1)) {
			fVec42[l123] = 0.0f;
		}
		for (int l124 = 0; l124 < 2; l124 = faust_wrap_add(l124, 1)) {
			fRec83[l124] = 0.0f;
		}
		for (int l125 = 0; l125 < 2; l125 = faust_wrap_add(l125, 1)) {
			fVec43[l125] = 0.0f;
		}
		for (int l126 = 0; l126 < 2; l126 = faust_wrap_add(l126, 1)) {
			fRec85[l126] = 0.0f;
		}
		for (int l127 = 0; l127 < 2; l127 = faust_wrap_add(l127, 1)) {
			iRec86[l127] = 0;
		}
		for (int l128 = 0; l128 < 2; l128 = faust_wrap_add(l128, 1)) {
			iRec84[l128] = 0;
		}
		for (int l129 = 0; l129 < 2; l129 = faust_wrap_add(l129, 1)) {
			fVec44[l129] = 0.0f;
		}
		for (int l130 = 0; l130 < 2; l130 = faust_wrap_add(l130, 1)) {
			fRec87[l130] = 0.0f;
		}
		for (int l131 = 0; l131 < 2; l131 = faust_wrap_add(l131, 1)) {
			fVec45[l131] = 0.0f;
		}
		for (int l132 = 0; l132 < 2; l132 = faust_wrap_add(l132, 1)) {
			fRec89[l132] = 0.0f;
		}
		for (int l133 = 0; l133 < 2; l133 = faust_wrap_add(l133, 1)) {
			iRec90[l133] = 0;
		}
		for (int l134 = 0; l134 < 2; l134 = faust_wrap_add(l134, 1)) {
			iRec88[l134] = 0;
		}
		for (int l135 = 0; l135 < 2; l135 = faust_wrap_add(l135, 1)) {
			fVec46[l135] = 0.0f;
		}
		for (int l136 = 0; l136 < 2; l136 = faust_wrap_add(l136, 1)) {
			fRec91[l136] = 0.0f;
		}
		for (int l137 = 0; l137 < 2; l137 = faust_wrap_add(l137, 1)) {
			fVec47[l137] = 0.0f;
		}
		for (int l138 = 0; l138 < 2; l138 = faust_wrap_add(l138, 1)) {
			fRec93[l138] = 0.0f;
		}
		for (int l139 = 0; l139 < 2; l139 = faust_wrap_add(l139, 1)) {
			iRec94[l139] = 0;
		}
		for (int l140 = 0; l140 < 2; l140 = faust_wrap_add(l140, 1)) {
			iRec92[l140] = 0;
		}
		for (int l141 = 0; l141 < 2; l141 = faust_wrap_add(l141, 1)) {
			fVec48[l141] = 0.0f;
		}
		for (int l142 = 0; l142 < 2; l142 = faust_wrap_add(l142, 1)) {
			fRec95[l142] = 0.0f;
		}
		for (int l143 = 0; l143 < 2; l143 = faust_wrap_add(l143, 1)) {
			fVec49[l143] = 0.0f;
		}
		for (int l144 = 0; l144 < 2; l144 = faust_wrap_add(l144, 1)) {
			fRec97[l144] = 0.0f;
		}
		for (int l145 = 0; l145 < 2; l145 = faust_wrap_add(l145, 1)) {
			iRec98[l145] = 0;
		}
		for (int l146 = 0; l146 < 2; l146 = faust_wrap_add(l146, 1)) {
			iRec96[l146] = 0;
		}
		for (int l147 = 0; l147 < 2; l147 = faust_wrap_add(l147, 1)) {
			fVec50[l147] = 0.0f;
		}
		for (int l148 = 0; l148 < 2; l148 = faust_wrap_add(l148, 1)) {
			fRec99[l148] = 0.0f;
		}
		for (int l149 = 0; l149 < 2; l149 = faust_wrap_add(l149, 1)) {
			fVec51[l149] = 0.0f;
		}
		for (int l150 = 0; l150 < 2; l150 = faust_wrap_add(l150, 1)) {
			fRec101[l150] = 0.0f;
		}
		for (int l151 = 0; l151 < 2; l151 = faust_wrap_add(l151, 1)) {
			iRec102[l151] = 0;
		}
		for (int l152 = 0; l152 < 2; l152 = faust_wrap_add(l152, 1)) {
			iRec100[l152] = 0;
		}
		for (int l153 = 0; l153 < 2; l153 = faust_wrap_add(l153, 1)) {
			fVec52[l153] = 0.0f;
		}
		for (int l154 = 0; l154 < 2; l154 = faust_wrap_add(l154, 1)) {
			fRec103[l154] = 0.0f;
		}
		for (int l155 = 0; l155 < 2; l155 = faust_wrap_add(l155, 1)) {
			fVec53[l155] = 0.0f;
		}
		for (int l156 = 0; l156 < 2; l156 = faust_wrap_add(l156, 1)) {
			fRec105[l156] = 0.0f;
		}
		for (int l157 = 0; l157 < 2; l157 = faust_wrap_add(l157, 1)) {
			iRec106[l157] = 0;
		}
		for (int l158 = 0; l158 < 2; l158 = faust_wrap_add(l158, 1)) {
			iRec104[l158] = 0;
		}
		for (int l159 = 0; l159 < 2; l159 = faust_wrap_add(l159, 1)) {
			fVec54[l159] = 0.0f;
		}
		for (int l160 = 0; l160 < 2; l160 = faust_wrap_add(l160, 1)) {
			fRec107[l160] = 0.0f;
		}
		for (int l161 = 0; l161 < 2; l161 = faust_wrap_add(l161, 1)) {
			fVec55[l161] = 0.0f;
		}
		for (int l162 = 0; l162 < 2; l162 = faust_wrap_add(l162, 1)) {
			fRec109[l162] = 0.0f;
		}
		for (int l163 = 0; l163 < 2; l163 = faust_wrap_add(l163, 1)) {
			iRec110[l163] = 0;
		}
		for (int l164 = 0; l164 < 2; l164 = faust_wrap_add(l164, 1)) {
			iRec108[l164] = 0;
		}
		for (int l165 = 0; l165 < 2; l165 = faust_wrap_add(l165, 1)) {
			fVec56[l165] = 0.0f;
		}
		for (int l166 = 0; l166 < 2; l166 = faust_wrap_add(l166, 1)) {
			fRec111[l166] = 0.0f;
		}
		for (int l167 = 0; l167 < 2; l167 = faust_wrap_add(l167, 1)) {
			fVec57[l167] = 0.0f;
		}
		for (int l168 = 0; l168 < 2; l168 = faust_wrap_add(l168, 1)) {
			fRec113[l168] = 0.0f;
		}
		for (int l169 = 0; l169 < 2; l169 = faust_wrap_add(l169, 1)) {
			iRec114[l169] = 0;
		}
		for (int l170 = 0; l170 < 2; l170 = faust_wrap_add(l170, 1)) {
			iRec112[l170] = 0;
		}
		for (int l171 = 0; l171 < 2; l171 = faust_wrap_add(l171, 1)) {
			fVec58[l171] = 0.0f;
		}
		for (int l172 = 0; l172 < 2; l172 = faust_wrap_add(l172, 1)) {
			fRec115[l172] = 0.0f;
		}
		for (int l173 = 0; l173 < 2; l173 = faust_wrap_add(l173, 1)) {
			fVec59[l173] = 0.0f;
		}
		for (int l174 = 0; l174 < 2; l174 = faust_wrap_add(l174, 1)) {
			fRec117[l174] = 0.0f;
		}
		for (int l175 = 0; l175 < 2; l175 = faust_wrap_add(l175, 1)) {
			iRec118[l175] = 0;
		}
		for (int l176 = 0; l176 < 2; l176 = faust_wrap_add(l176, 1)) {
			iRec116[l176] = 0;
		}
		for (int l177 = 0; l177 < 2; l177 = faust_wrap_add(l177, 1)) {
			fVec60[l177] = 0.0f;
		}
		for (int l178 = 0; l178 < 2; l178 = faust_wrap_add(l178, 1)) {
			fRec119[l178] = 0.0f;
		}
		for (int l179 = 0; l179 < 2; l179 = faust_wrap_add(l179, 1)) {
			fVec61[l179] = 0.0f;
		}
		for (int l180 = 0; l180 < 2; l180 = faust_wrap_add(l180, 1)) {
			fRec121[l180] = 0.0f;
		}
		for (int l181 = 0; l181 < 2; l181 = faust_wrap_add(l181, 1)) {
			iRec122[l181] = 0;
		}
		for (int l182 = 0; l182 < 2; l182 = faust_wrap_add(l182, 1)) {
			iRec120[l182] = 0;
		}
		for (int l183 = 0; l183 < 2; l183 = faust_wrap_add(l183, 1)) {
			fVec62[l183] = 0.0f;
		}
		for (int l184 = 0; l184 < 2; l184 = faust_wrap_add(l184, 1)) {
			fRec123[l184] = 0.0f;
		}
		for (int l185 = 0; l185 < 2; l185 = faust_wrap_add(l185, 1)) {
			fVec63[l185] = 0.0f;
		}
		for (int l186 = 0; l186 < 2; l186 = faust_wrap_add(l186, 1)) {
			fRec125[l186] = 0.0f;
		}
		for (int l187 = 0; l187 < 2; l187 = faust_wrap_add(l187, 1)) {
			iRec126[l187] = 0;
		}
		for (int l188 = 0; l188 < 2; l188 = faust_wrap_add(l188, 1)) {
			iRec124[l188] = 0;
		}
		for (int l189 = 0; l189 < 2; l189 = faust_wrap_add(l189, 1)) {
			fVec64[l189] = 0.0f;
		}
		for (int l190 = 0; l190 < 2; l190 = faust_wrap_add(l190, 1)) {
			fRec127[l190] = 0.0f;
		}
		for (int l191 = 0; l191 < 2; l191 = faust_wrap_add(l191, 1)) {
			fVec65[l191] = 0.0f;
		}
		for (int l192 = 0; l192 < 2; l192 = faust_wrap_add(l192, 1)) {
			fRec129[l192] = 0.0f;
		}
		for (int l193 = 0; l193 < 2; l193 = faust_wrap_add(l193, 1)) {
			iRec130[l193] = 0;
		}
		for (int l194 = 0; l194 < 2; l194 = faust_wrap_add(l194, 1)) {
			iRec128[l194] = 0;
		}
		for (int l195 = 0; l195 < 2; l195 = faust_wrap_add(l195, 1)) {
			fVec66[l195] = 0.0f;
		}
		for (int l196 = 0; l196 < 2; l196 = faust_wrap_add(l196, 1)) {
			fRec131[l196] = 0.0f;
		}
		for (int l197 = 0; l197 < 2; l197 = faust_wrap_add(l197, 1)) {
			fRec0[l197] = 0.0f;
		}
		for (int l198 = 0; l198 < 2; l198 = faust_wrap_add(l198, 1)) {
			fRec1[l198] = 0.0f;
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
	
	virtual WifiAdditiveDsp* clone() {
		return new WifiAdditiveDsp(*this);
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("wifi_additive");
		ui_interface->declare(&fHslider1, "unit", "Hz");
		ui_interface->addHorizontalSlider("brightness", &fHslider1, FAUSTFLOAT(1.2e+04f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(2e+04f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("gain", &fHslider0, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("headroom", &fHslider68, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.1f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->addHorizontalSlider("norm", &fHslider2, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider16, "unit", "Hz");
		ui_interface->addHorizontalSlider("p10f", &fHslider16, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+03f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("p10g", &fHslider17, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider18, "unit", "Hz");
		ui_interface->addHorizontalSlider("p11f", &fHslider18, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+03f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("p11g", &fHslider19, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider20, "unit", "Hz");
		ui_interface->addHorizontalSlider("p12f", &fHslider20, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+03f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("p12g", &fHslider21, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider22, "unit", "Hz");
		ui_interface->addHorizontalSlider("p13f", &fHslider22, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+03f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("p13g", &fHslider23, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider24, "unit", "Hz");
		ui_interface->addHorizontalSlider("p14f", &fHslider24, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+03f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("p14g", &fHslider25, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider26, "unit", "Hz");
		ui_interface->addHorizontalSlider("p15f", &fHslider26, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+03f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("p15g", &fHslider27, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider28, "unit", "Hz");
		ui_interface->addHorizontalSlider("p16f", &fHslider28, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+03f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("p16g", &fHslider29, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider60, "unit", "Hz");
		ui_interface->addHorizontalSlider("p17f", &fHslider60, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+03f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("p17g", &fHslider61, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider30, "unit", "Hz");
		ui_interface->addHorizontalSlider("p18f", &fHslider30, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+03f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("p18g", &fHslider31, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider32, "unit", "Hz");
		ui_interface->addHorizontalSlider("p19f", &fHslider32, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+03f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("p19g", &fHslider33, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider54, "unit", "Hz");
		ui_interface->addHorizontalSlider("p1f", &fHslider54, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+03f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("p1g", &fHslider55, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider34, "unit", "Hz");
		ui_interface->addHorizontalSlider("p20f", &fHslider34, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+03f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("p20g", &fHslider35, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider62, "unit", "Hz");
		ui_interface->addHorizontalSlider("p21f", &fHslider62, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+03f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("p21g", &fHslider63, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider36, "unit", "Hz");
		ui_interface->addHorizontalSlider("p22f", &fHslider36, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+03f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("p22g", &fHslider37, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider38, "unit", "Hz");
		ui_interface->addHorizontalSlider("p23f", &fHslider38, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+03f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("p23g", &fHslider39, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider40, "unit", "Hz");
		ui_interface->addHorizontalSlider("p24f", &fHslider40, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+03f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("p24g", &fHslider41, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider42, "unit", "Hz");
		ui_interface->addHorizontalSlider("p25f", &fHslider42, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+03f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("p25g", &fHslider43, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider44, "unit", "Hz");
		ui_interface->addHorizontalSlider("p26f", &fHslider44, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+03f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("p26g", &fHslider45, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider64, "unit", "Hz");
		ui_interface->addHorizontalSlider("p27f", &fHslider64, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+03f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("p27g", &fHslider65, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider66, "unit", "Hz");
		ui_interface->addHorizontalSlider("p28f", &fHslider66, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+03f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("p28g", &fHslider67, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider46, "unit", "Hz");
		ui_interface->addHorizontalSlider("p29f", &fHslider46, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+03f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("p29g", &fHslider47, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider3, "unit", "Hz");
		ui_interface->addHorizontalSlider("p2f", &fHslider3, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+03f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("p2g", &fHslider5, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider48, "unit", "Hz");
		ui_interface->addHorizontalSlider("p30f", &fHslider48, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+03f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("p30g", &fHslider49, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider50, "unit", "Hz");
		ui_interface->addHorizontalSlider("p31f", &fHslider50, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+03f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("p31g", &fHslider51, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider52, "unit", "Hz");
		ui_interface->addHorizontalSlider("p32f", &fHslider52, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+03f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("p32g", &fHslider53, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider56, "unit", "Hz");
		ui_interface->addHorizontalSlider("p3f", &fHslider56, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+03f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("p3g", &fHslider57, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider6, "unit", "Hz");
		ui_interface->addHorizontalSlider("p4f", &fHslider6, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+03f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("p4g", &fHslider7, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider8, "unit", "Hz");
		ui_interface->addHorizontalSlider("p5f", &fHslider8, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+03f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("p5g", &fHslider9, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider10, "unit", "Hz");
		ui_interface->addHorizontalSlider("p6f", &fHslider10, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+03f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("p6g", &fHslider11, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider12, "unit", "Hz");
		ui_interface->addHorizontalSlider("p7f", &fHslider12, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+03f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("p7g", &fHslider13, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider58, "unit", "Hz");
		ui_interface->addHorizontalSlider("p8f", &fHslider58, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+03f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("p8g", &fHslider59, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider14, "unit", "Hz");
		ui_interface->addHorizontalSlider("p9f", &fHslider14, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(4e+03f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("p9g", &fHslider15, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.001f));
		ui_interface->declare(&fHslider4, "unit", "s");
		ui_interface->addHorizontalSlider("smooth", &fHslider4, FAUSTFLOAT(3.0f), FAUSTFLOAT(0.01f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.001f));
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
		float fSlow6 = static_cast<float>(fHslider3);
		float fSlow7 = ((0) ? 0.0f : std::exp(-(fConst3 / ((0) ? 1.0f : std::max<float>(static_cast<float>(fHslider4), 0.001f)))));
		float fSlow8 = static_cast<float>(fHslider5);
		float fSlow9 = static_cast<float>(fHslider6);
		float fSlow10 = static_cast<float>(fHslider7);
		float fSlow11 = static_cast<float>(fHslider8);
		float fSlow12 = static_cast<float>(fHslider9);
		float fSlow13 = static_cast<float>(fHslider10);
		float fSlow14 = static_cast<float>(fHslider11);
		float fSlow15 = static_cast<float>(fHslider12);
		float fSlow16 = static_cast<float>(fHslider13);
		float fSlow17 = static_cast<float>(fHslider14);
		float fSlow18 = static_cast<float>(fHslider15);
		float fSlow19 = static_cast<float>(fHslider16);
		float fSlow20 = static_cast<float>(fHslider17);
		float fSlow21 = static_cast<float>(fHslider18);
		float fSlow22 = static_cast<float>(fHslider19);
		float fSlow23 = static_cast<float>(fHslider20);
		float fSlow24 = static_cast<float>(fHslider21);
		float fSlow25 = static_cast<float>(fHslider22);
		float fSlow26 = static_cast<float>(fHslider23);
		float fSlow27 = static_cast<float>(fHslider24);
		float fSlow28 = static_cast<float>(fHslider25);
		float fSlow29 = static_cast<float>(fHslider26);
		float fSlow30 = static_cast<float>(fHslider27);
		float fSlow31 = static_cast<float>(fHslider28);
		float fSlow32 = static_cast<float>(fHslider29);
		float fSlow33 = static_cast<float>(fHslider30);
		float fSlow34 = static_cast<float>(fHslider31);
		float fSlow35 = static_cast<float>(fHslider32);
		float fSlow36 = static_cast<float>(fHslider33);
		float fSlow37 = static_cast<float>(fHslider34);
		float fSlow38 = static_cast<float>(fHslider35);
		float fSlow39 = static_cast<float>(fHslider36);
		float fSlow40 = static_cast<float>(fHslider37);
		float fSlow41 = static_cast<float>(fHslider38);
		float fSlow42 = static_cast<float>(fHslider39);
		float fSlow43 = static_cast<float>(fHslider40);
		float fSlow44 = static_cast<float>(fHslider41);
		float fSlow45 = static_cast<float>(fHslider42);
		float fSlow46 = static_cast<float>(fHslider43);
		float fSlow47 = static_cast<float>(fHslider44);
		float fSlow48 = static_cast<float>(fHslider45);
		float fSlow49 = static_cast<float>(fHslider46);
		float fSlow50 = static_cast<float>(fHslider47);
		float fSlow51 = static_cast<float>(fHslider48);
		float fSlow52 = static_cast<float>(fHslider49);
		float fSlow53 = static_cast<float>(fHslider50);
		float fSlow54 = static_cast<float>(fHslider51);
		float fSlow55 = static_cast<float>(fHslider52);
		float fSlow56 = static_cast<float>(fHslider53);
		float fSlow57 = static_cast<float>(fHslider54);
		float fSlow58 = static_cast<float>(fHslider55);
		float fSlow59 = static_cast<float>(fHslider56);
		float fSlow60 = static_cast<float>(fHslider57);
		float fSlow61 = static_cast<float>(fHslider58);
		float fSlow62 = static_cast<float>(fHslider59);
		float fSlow63 = static_cast<float>(fHslider60);
		float fSlow64 = static_cast<float>(fHslider61);
		float fSlow65 = static_cast<float>(fHslider62);
		float fSlow66 = static_cast<float>(fHslider63);
		float fSlow67 = static_cast<float>(fHslider64);
		float fSlow68 = static_cast<float>(fHslider65);
		float fSlow69 = static_cast<float>(fHslider66);
		float fSlow70 = static_cast<float>(fHslider67);
		float fSlow71 = 0.25f * static_cast<float>(fHslider68);
		float fSlow72 = 2.0f * fSlow1;
		for (int i0 = 0; i0 < count; i0 = faust_wrap_add(i0, 1)) {
			iVec0[0] = 1;
			int iTemp0 = faust_wrap_sub(1, iVec0[1]);
			fVec2[0] = fSlow6;
			fRec4[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec2[1] - fSlow6) + fRec4[1]);
			float fTemp1 = fConst3 * (fSlow6 + fRec4[0]);
			float fTemp2 = 1.0737418e+09f * (fTemp1 - std::rint(fTemp1));
			float fTemp3 = std::floor(fTemp2);
			int iTemp4 = faust_wrap_add(iRec5[1], static_cast<int>(16777216.0f * (fTemp2 - fTemp3)));
			iRec5[0] = ((iTemp0) ? 0 : iTemp4 & 16777215);
			iRec3[0] = ((iTemp0) ? 0 : (faust_wrap_add(faust_wrap_add(iRec3[1], static_cast<int>(fTemp3)), iTemp4 >> 24)) & 1073741823);
			int iTemp5 = std::max<int>(0, std::min<int>(static_cast<int>(0.00390625f * static_cast<float>(iRec3[0] >> 6)), 65535));
			fVec4[0] = fSlow8;
			fRec7[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec4[1] - fSlow8) + fRec7[1]);
			float fTemp6 = fSlow8 + fRec7[0];
			fVec5[0] = fSlow9;
			fRec9[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec5[1] - fSlow9) + fRec9[1]);
			float fTemp7 = fConst3 * (fSlow9 + fRec9[0]);
			float fTemp8 = 1.0737418e+09f * (fTemp7 - std::rint(fTemp7));
			float fTemp9 = std::floor(fTemp8);
			int iTemp10 = faust_wrap_add(iRec10[1], static_cast<int>(16777216.0f * (fTemp8 - fTemp9)));
			iRec10[0] = ((iTemp0) ? 0 : iTemp10 & 16777215);
			iRec8[0] = ((iTemp0) ? 0 : (faust_wrap_add(faust_wrap_add(iRec8[1], static_cast<int>(fTemp9)), iTemp10 >> 24)) & 1073741823);
			int iTemp11 = std::max<int>(0, std::min<int>(static_cast<int>(0.00390625f * static_cast<float>(iRec8[0] >> 6)), 65535));
			fVec6[0] = fSlow10;
			fRec11[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec6[1] - fSlow10) + fRec11[1]);
			float fTemp12 = fSlow10 + fRec11[0];
			fVec7[0] = fSlow11;
			fRec13[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec7[1] - fSlow11) + fRec13[1]);
			float fTemp13 = fConst3 * (fSlow11 + fRec13[0]);
			float fTemp14 = 1.0737418e+09f * (fTemp13 - std::rint(fTemp13));
			float fTemp15 = std::floor(fTemp14);
			int iTemp16 = faust_wrap_add(iRec14[1], static_cast<int>(16777216.0f * (fTemp14 - fTemp15)));
			iRec14[0] = ((iTemp0) ? 0 : iTemp16 & 16777215);
			iRec12[0] = ((iTemp0) ? 0 : (faust_wrap_add(faust_wrap_add(iRec12[1], static_cast<int>(fTemp15)), iTemp16 >> 24)) & 1073741823);
			int iTemp17 = std::max<int>(0, std::min<int>(static_cast<int>(0.00390625f * static_cast<float>(iRec12[0] >> 6)), 65535));
			fVec8[0] = fSlow12;
			fRec15[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec8[1] - fSlow12) + fRec15[1]);
			float fTemp18 = fSlow12 + fRec15[0];
			fVec9[0] = fSlow13;
			fRec17[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec9[1] - fSlow13) + fRec17[1]);
			float fTemp19 = fConst3 * (fSlow13 + fRec17[0]);
			float fTemp20 = 1.0737418e+09f * (fTemp19 - std::rint(fTemp19));
			float fTemp21 = std::floor(fTemp20);
			int iTemp22 = faust_wrap_add(iRec18[1], static_cast<int>(16777216.0f * (fTemp20 - fTemp21)));
			iRec18[0] = ((iTemp0) ? 0 : iTemp22 & 16777215);
			iRec16[0] = ((iTemp0) ? 0 : (faust_wrap_add(faust_wrap_add(iRec16[1], static_cast<int>(fTemp21)), iTemp22 >> 24)) & 1073741823);
			int iTemp23 = std::max<int>(0, std::min<int>(static_cast<int>(0.00390625f * static_cast<float>(iRec16[0] >> 6)), 65535));
			fVec10[0] = fSlow14;
			fRec19[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec10[1] - fSlow14) + fRec19[1]);
			float fTemp24 = fSlow14 + fRec19[0];
			fVec11[0] = fSlow15;
			fRec21[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec11[1] - fSlow15) + fRec21[1]);
			float fTemp25 = fConst3 * (fSlow15 + fRec21[0]);
			float fTemp26 = 1.0737418e+09f * (fTemp25 - std::rint(fTemp25));
			float fTemp27 = std::floor(fTemp26);
			int iTemp28 = faust_wrap_add(iRec22[1], static_cast<int>(16777216.0f * (fTemp26 - fTemp27)));
			iRec22[0] = ((iTemp0) ? 0 : iTemp28 & 16777215);
			iRec20[0] = ((iTemp0) ? 0 : (faust_wrap_add(faust_wrap_add(iRec20[1], static_cast<int>(fTemp27)), iTemp28 >> 24)) & 1073741823);
			int iTemp29 = std::max<int>(0, std::min<int>(static_cast<int>(0.00390625f * static_cast<float>(iRec20[0] >> 6)), 65535));
			fVec12[0] = fSlow16;
			fRec23[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec12[1] - fSlow16) + fRec23[1]);
			float fTemp30 = fSlow16 + fRec23[0];
			fVec13[0] = fSlow17;
			fRec25[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec13[1] - fSlow17) + fRec25[1]);
			float fTemp31 = fConst3 * (fSlow17 + fRec25[0]);
			float fTemp32 = 1.0737418e+09f * (fTemp31 - std::rint(fTemp31));
			float fTemp33 = std::floor(fTemp32);
			int iTemp34 = faust_wrap_add(iRec26[1], static_cast<int>(16777216.0f * (fTemp32 - fTemp33)));
			iRec26[0] = ((iTemp0) ? 0 : iTemp34 & 16777215);
			iRec24[0] = ((iTemp0) ? 0 : (faust_wrap_add(faust_wrap_add(iRec24[1], static_cast<int>(fTemp33)), iTemp34 >> 24)) & 1073741823);
			int iTemp35 = std::max<int>(0, std::min<int>(static_cast<int>(0.00390625f * static_cast<float>(iRec24[0] >> 6)), 65535));
			fVec14[0] = fSlow18;
			fRec27[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec14[1] - fSlow18) + fRec27[1]);
			float fTemp36 = fSlow18 + fRec27[0];
			fVec15[0] = fSlow19;
			fRec29[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec15[1] - fSlow19) + fRec29[1]);
			float fTemp37 = fConst3 * (fSlow19 + fRec29[0]);
			float fTemp38 = 1.0737418e+09f * (fTemp37 - std::rint(fTemp37));
			float fTemp39 = std::floor(fTemp38);
			int iTemp40 = faust_wrap_add(iRec30[1], static_cast<int>(16777216.0f * (fTemp38 - fTemp39)));
			iRec30[0] = ((iTemp0) ? 0 : iTemp40 & 16777215);
			iRec28[0] = ((iTemp0) ? 0 : (faust_wrap_add(faust_wrap_add(iRec28[1], static_cast<int>(fTemp39)), iTemp40 >> 24)) & 1073741823);
			int iTemp41 = std::max<int>(0, std::min<int>(static_cast<int>(0.00390625f * static_cast<float>(iRec28[0] >> 6)), 65535));
			fVec16[0] = fSlow20;
			fRec31[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec16[1] - fSlow20) + fRec31[1]);
			float fTemp42 = fSlow20 + fRec31[0];
			fVec17[0] = fSlow21;
			fRec33[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec17[1] - fSlow21) + fRec33[1]);
			float fTemp43 = fConst3 * (fSlow21 + fRec33[0]);
			float fTemp44 = 1.0737418e+09f * (fTemp43 - std::rint(fTemp43));
			float fTemp45 = std::floor(fTemp44);
			int iTemp46 = faust_wrap_add(iRec34[1], static_cast<int>(16777216.0f * (fTemp44 - fTemp45)));
			iRec34[0] = ((iTemp0) ? 0 : iTemp46 & 16777215);
			iRec32[0] = ((iTemp0) ? 0 : (faust_wrap_add(faust_wrap_add(iRec32[1], static_cast<int>(fTemp45)), iTemp46 >> 24)) & 1073741823);
			int iTemp47 = std::max<int>(0, std::min<int>(static_cast<int>(0.00390625f * static_cast<float>(iRec32[0] >> 6)), 65535));
			fVec18[0] = fSlow22;
			fRec35[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec18[1] - fSlow22) + fRec35[1]);
			float fTemp48 = fSlow22 + fRec35[0];
			fVec19[0] = fSlow23;
			fRec37[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec19[1] - fSlow23) + fRec37[1]);
			float fTemp49 = fConst3 * (fSlow23 + fRec37[0]);
			float fTemp50 = 1.0737418e+09f * (fTemp49 - std::rint(fTemp49));
			float fTemp51 = std::floor(fTemp50);
			int iTemp52 = faust_wrap_add(iRec38[1], static_cast<int>(16777216.0f * (fTemp50 - fTemp51)));
			iRec38[0] = ((iTemp0) ? 0 : iTemp52 & 16777215);
			iRec36[0] = ((iTemp0) ? 0 : (faust_wrap_add(faust_wrap_add(iRec36[1], static_cast<int>(fTemp51)), iTemp52 >> 24)) & 1073741823);
			int iTemp53 = std::max<int>(0, std::min<int>(static_cast<int>(0.00390625f * static_cast<float>(iRec36[0] >> 6)), 65535));
			fVec20[0] = fSlow24;
			fRec39[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec20[1] - fSlow24) + fRec39[1]);
			float fTemp54 = fSlow24 + fRec39[0];
			fVec21[0] = fSlow25;
			fRec41[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec21[1] - fSlow25) + fRec41[1]);
			float fTemp55 = fConst3 * (fSlow25 + fRec41[0]);
			float fTemp56 = 1.0737418e+09f * (fTemp55 - std::rint(fTemp55));
			float fTemp57 = std::floor(fTemp56);
			int iTemp58 = faust_wrap_add(iRec42[1], static_cast<int>(16777216.0f * (fTemp56 - fTemp57)));
			iRec42[0] = ((iTemp0) ? 0 : iTemp58 & 16777215);
			iRec40[0] = ((iTemp0) ? 0 : (faust_wrap_add(faust_wrap_add(iRec40[1], static_cast<int>(fTemp57)), iTemp58 >> 24)) & 1073741823);
			int iTemp59 = std::max<int>(0, std::min<int>(static_cast<int>(0.00390625f * static_cast<float>(iRec40[0] >> 6)), 65535));
			fVec22[0] = fSlow26;
			fRec43[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec22[1] - fSlow26) + fRec43[1]);
			float fTemp60 = fSlow26 + fRec43[0];
			fVec23[0] = fSlow27;
			fRec45[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec23[1] - fSlow27) + fRec45[1]);
			float fTemp61 = fConst3 * (fSlow27 + fRec45[0]);
			float fTemp62 = 1.0737418e+09f * (fTemp61 - std::rint(fTemp61));
			float fTemp63 = std::floor(fTemp62);
			int iTemp64 = faust_wrap_add(iRec46[1], static_cast<int>(16777216.0f * (fTemp62 - fTemp63)));
			iRec46[0] = ((iTemp0) ? 0 : iTemp64 & 16777215);
			iRec44[0] = ((iTemp0) ? 0 : (faust_wrap_add(faust_wrap_add(iRec44[1], static_cast<int>(fTemp63)), iTemp64 >> 24)) & 1073741823);
			int iTemp65 = std::max<int>(0, std::min<int>(static_cast<int>(0.00390625f * static_cast<float>(iRec44[0] >> 6)), 65535));
			fVec24[0] = fSlow28;
			fRec47[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec24[1] - fSlow28) + fRec47[1]);
			float fTemp66 = fSlow28 + fRec47[0];
			fVec25[0] = fSlow29;
			fRec49[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec25[1] - fSlow29) + fRec49[1]);
			float fTemp67 = fConst3 * (fSlow29 + fRec49[0]);
			float fTemp68 = 1.0737418e+09f * (fTemp67 - std::rint(fTemp67));
			float fTemp69 = std::floor(fTemp68);
			int iTemp70 = faust_wrap_add(iRec50[1], static_cast<int>(16777216.0f * (fTemp68 - fTemp69)));
			iRec50[0] = ((iTemp0) ? 0 : iTemp70 & 16777215);
			iRec48[0] = ((iTemp0) ? 0 : (faust_wrap_add(faust_wrap_add(iRec48[1], static_cast<int>(fTemp69)), iTemp70 >> 24)) & 1073741823);
			int iTemp71 = std::max<int>(0, std::min<int>(static_cast<int>(0.00390625f * static_cast<float>(iRec48[0] >> 6)), 65535));
			fVec26[0] = fSlow30;
			fRec51[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec26[1] - fSlow30) + fRec51[1]);
			float fTemp72 = fSlow30 + fRec51[0];
			fVec27[0] = fSlow31;
			fRec53[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec27[1] - fSlow31) + fRec53[1]);
			float fTemp73 = fConst3 * (fSlow31 + fRec53[0]);
			float fTemp74 = 1.0737418e+09f * (fTemp73 - std::rint(fTemp73));
			float fTemp75 = std::floor(fTemp74);
			int iTemp76 = faust_wrap_add(iRec54[1], static_cast<int>(16777216.0f * (fTemp74 - fTemp75)));
			iRec54[0] = ((iTemp0) ? 0 : iTemp76 & 16777215);
			iRec52[0] = ((iTemp0) ? 0 : (faust_wrap_add(faust_wrap_add(iRec52[1], static_cast<int>(fTemp75)), iTemp76 >> 24)) & 1073741823);
			int iTemp77 = std::max<int>(0, std::min<int>(static_cast<int>(0.00390625f * static_cast<float>(iRec52[0] >> 6)), 65535));
			fVec28[0] = fSlow32;
			fRec55[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec28[1] - fSlow32) + fRec55[1]);
			float fTemp78 = fSlow32 + fRec55[0];
			fVec29[0] = fSlow33;
			fRec57[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec29[1] - fSlow33) + fRec57[1]);
			float fTemp79 = fConst3 * (fSlow33 + fRec57[0]);
			float fTemp80 = 1.0737418e+09f * (fTemp79 - std::rint(fTemp79));
			float fTemp81 = std::floor(fTemp80);
			int iTemp82 = faust_wrap_add(iRec58[1], static_cast<int>(16777216.0f * (fTemp80 - fTemp81)));
			iRec58[0] = ((iTemp0) ? 0 : iTemp82 & 16777215);
			iRec56[0] = ((iTemp0) ? 0 : (faust_wrap_add(faust_wrap_add(iRec56[1], static_cast<int>(fTemp81)), iTemp82 >> 24)) & 1073741823);
			int iTemp83 = std::max<int>(0, std::min<int>(static_cast<int>(0.00390625f * static_cast<float>(iRec56[0] >> 6)), 65535));
			fVec30[0] = fSlow34;
			fRec59[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec30[1] - fSlow34) + fRec59[1]);
			float fTemp84 = fSlow34 + fRec59[0];
			fVec31[0] = fSlow35;
			fRec61[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec31[1] - fSlow35) + fRec61[1]);
			float fTemp85 = fConst3 * (fSlow35 + fRec61[0]);
			float fTemp86 = 1.0737418e+09f * (fTemp85 - std::rint(fTemp85));
			float fTemp87 = std::floor(fTemp86);
			int iTemp88 = faust_wrap_add(iRec62[1], static_cast<int>(16777216.0f * (fTemp86 - fTemp87)));
			iRec62[0] = ((iTemp0) ? 0 : iTemp88 & 16777215);
			iRec60[0] = ((iTemp0) ? 0 : (faust_wrap_add(faust_wrap_add(iRec60[1], static_cast<int>(fTemp87)), iTemp88 >> 24)) & 1073741823);
			int iTemp89 = std::max<int>(0, std::min<int>(static_cast<int>(0.00390625f * static_cast<float>(iRec60[0] >> 6)), 65535));
			fVec32[0] = fSlow36;
			fRec63[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec32[1] - fSlow36) + fRec63[1]);
			float fTemp90 = fSlow36 + fRec63[0];
			fVec33[0] = fSlow37;
			fRec65[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec33[1] - fSlow37) + fRec65[1]);
			float fTemp91 = fConst3 * (fSlow37 + fRec65[0]);
			float fTemp92 = 1.0737418e+09f * (fTemp91 - std::rint(fTemp91));
			float fTemp93 = std::floor(fTemp92);
			int iTemp94 = faust_wrap_add(iRec66[1], static_cast<int>(16777216.0f * (fTemp92 - fTemp93)));
			iRec66[0] = ((iTemp0) ? 0 : iTemp94 & 16777215);
			iRec64[0] = ((iTemp0) ? 0 : (faust_wrap_add(faust_wrap_add(iRec64[1], static_cast<int>(fTemp93)), iTemp94 >> 24)) & 1073741823);
			int iTemp95 = std::max<int>(0, std::min<int>(static_cast<int>(0.00390625f * static_cast<float>(iRec64[0] >> 6)), 65535));
			fVec34[0] = fSlow38;
			fRec67[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec34[1] - fSlow38) + fRec67[1]);
			float fTemp96 = fSlow38 + fRec67[0];
			fVec35[0] = fSlow39;
			fRec69[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec35[1] - fSlow39) + fRec69[1]);
			float fTemp97 = fConst3 * (fSlow39 + fRec69[0]);
			float fTemp98 = 1.0737418e+09f * (fTemp97 - std::rint(fTemp97));
			float fTemp99 = std::floor(fTemp98);
			int iTemp100 = faust_wrap_add(iRec70[1], static_cast<int>(16777216.0f * (fTemp98 - fTemp99)));
			iRec70[0] = ((iTemp0) ? 0 : iTemp100 & 16777215);
			iRec68[0] = ((iTemp0) ? 0 : (faust_wrap_add(faust_wrap_add(iRec68[1], static_cast<int>(fTemp99)), iTemp100 >> 24)) & 1073741823);
			int iTemp101 = std::max<int>(0, std::min<int>(static_cast<int>(0.00390625f * static_cast<float>(iRec68[0] >> 6)), 65535));
			fVec36[0] = fSlow40;
			fRec71[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec36[1] - fSlow40) + fRec71[1]);
			float fTemp102 = fSlow40 + fRec71[0];
			fVec37[0] = fSlow41;
			fRec73[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec37[1] - fSlow41) + fRec73[1]);
			float fTemp103 = fConst3 * (fSlow41 + fRec73[0]);
			float fTemp104 = 1.0737418e+09f * (fTemp103 - std::rint(fTemp103));
			float fTemp105 = std::floor(fTemp104);
			int iTemp106 = faust_wrap_add(iRec74[1], static_cast<int>(16777216.0f * (fTemp104 - fTemp105)));
			iRec74[0] = ((iTemp0) ? 0 : iTemp106 & 16777215);
			iRec72[0] = ((iTemp0) ? 0 : (faust_wrap_add(faust_wrap_add(iRec72[1], static_cast<int>(fTemp105)), iTemp106 >> 24)) & 1073741823);
			int iTemp107 = std::max<int>(0, std::min<int>(static_cast<int>(0.00390625f * static_cast<float>(iRec72[0] >> 6)), 65535));
			fVec38[0] = fSlow42;
			fRec75[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec38[1] - fSlow42) + fRec75[1]);
			float fTemp108 = fSlow42 + fRec75[0];
			fVec39[0] = fSlow43;
			fRec77[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec39[1] - fSlow43) + fRec77[1]);
			float fTemp109 = fConst3 * (fSlow43 + fRec77[0]);
			float fTemp110 = 1.0737418e+09f * (fTemp109 - std::rint(fTemp109));
			float fTemp111 = std::floor(fTemp110);
			int iTemp112 = faust_wrap_add(iRec78[1], static_cast<int>(16777216.0f * (fTemp110 - fTemp111)));
			iRec78[0] = ((iTemp0) ? 0 : iTemp112 & 16777215);
			iRec76[0] = ((iTemp0) ? 0 : (faust_wrap_add(faust_wrap_add(iRec76[1], static_cast<int>(fTemp111)), iTemp112 >> 24)) & 1073741823);
			int iTemp113 = std::max<int>(0, std::min<int>(static_cast<int>(0.00390625f * static_cast<float>(iRec76[0] >> 6)), 65535));
			fVec40[0] = fSlow44;
			fRec79[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec40[1] - fSlow44) + fRec79[1]);
			float fTemp114 = fSlow44 + fRec79[0];
			fVec41[0] = fSlow45;
			fRec81[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec41[1] - fSlow45) + fRec81[1]);
			float fTemp115 = fConst3 * (fSlow45 + fRec81[0]);
			float fTemp116 = 1.0737418e+09f * (fTemp115 - std::rint(fTemp115));
			float fTemp117 = std::floor(fTemp116);
			int iTemp118 = faust_wrap_add(iRec82[1], static_cast<int>(16777216.0f * (fTemp116 - fTemp117)));
			iRec82[0] = ((iTemp0) ? 0 : iTemp118 & 16777215);
			iRec80[0] = ((iTemp0) ? 0 : (faust_wrap_add(faust_wrap_add(iRec80[1], static_cast<int>(fTemp117)), iTemp118 >> 24)) & 1073741823);
			int iTemp119 = std::max<int>(0, std::min<int>(static_cast<int>(0.00390625f * static_cast<float>(iRec80[0] >> 6)), 65535));
			fVec42[0] = fSlow46;
			fRec83[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec42[1] - fSlow46) + fRec83[1]);
			float fTemp120 = fSlow46 + fRec83[0];
			fVec43[0] = fSlow47;
			fRec85[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec43[1] - fSlow47) + fRec85[1]);
			float fTemp121 = fConst3 * (fSlow47 + fRec85[0]);
			float fTemp122 = 1.0737418e+09f * (fTemp121 - std::rint(fTemp121));
			float fTemp123 = std::floor(fTemp122);
			int iTemp124 = faust_wrap_add(iRec86[1], static_cast<int>(16777216.0f * (fTemp122 - fTemp123)));
			iRec86[0] = ((iTemp0) ? 0 : iTemp124 & 16777215);
			iRec84[0] = ((iTemp0) ? 0 : (faust_wrap_add(faust_wrap_add(iRec84[1], static_cast<int>(fTemp123)), iTemp124 >> 24)) & 1073741823);
			int iTemp125 = std::max<int>(0, std::min<int>(static_cast<int>(0.00390625f * static_cast<float>(iRec84[0] >> 6)), 65535));
			fVec44[0] = fSlow48;
			fRec87[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec44[1] - fSlow48) + fRec87[1]);
			float fTemp126 = fSlow48 + fRec87[0];
			fVec45[0] = fSlow49;
			fRec89[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec45[1] - fSlow49) + fRec89[1]);
			float fTemp127 = fConst3 * (fSlow49 + fRec89[0]);
			float fTemp128 = 1.0737418e+09f * (fTemp127 - std::rint(fTemp127));
			float fTemp129 = std::floor(fTemp128);
			int iTemp130 = faust_wrap_add(iRec90[1], static_cast<int>(16777216.0f * (fTemp128 - fTemp129)));
			iRec90[0] = ((iTemp0) ? 0 : iTemp130 & 16777215);
			iRec88[0] = ((iTemp0) ? 0 : (faust_wrap_add(faust_wrap_add(iRec88[1], static_cast<int>(fTemp129)), iTemp130 >> 24)) & 1073741823);
			int iTemp131 = std::max<int>(0, std::min<int>(static_cast<int>(0.00390625f * static_cast<float>(iRec88[0] >> 6)), 65535));
			fVec46[0] = fSlow50;
			fRec91[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec46[1] - fSlow50) + fRec91[1]);
			float fTemp132 = fSlow50 + fRec91[0];
			fVec47[0] = fSlow51;
			fRec93[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec47[1] - fSlow51) + fRec93[1]);
			float fTemp133 = fConst3 * (fSlow51 + fRec93[0]);
			float fTemp134 = 1.0737418e+09f * (fTemp133 - std::rint(fTemp133));
			float fTemp135 = std::floor(fTemp134);
			int iTemp136 = faust_wrap_add(iRec94[1], static_cast<int>(16777216.0f * (fTemp134 - fTemp135)));
			iRec94[0] = ((iTemp0) ? 0 : iTemp136 & 16777215);
			iRec92[0] = ((iTemp0) ? 0 : (faust_wrap_add(faust_wrap_add(iRec92[1], static_cast<int>(fTemp135)), iTemp136 >> 24)) & 1073741823);
			int iTemp137 = std::max<int>(0, std::min<int>(static_cast<int>(0.00390625f * static_cast<float>(iRec92[0] >> 6)), 65535));
			fVec48[0] = fSlow52;
			fRec95[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec48[1] - fSlow52) + fRec95[1]);
			float fTemp138 = fSlow52 + fRec95[0];
			fVec49[0] = fSlow53;
			fRec97[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec49[1] - fSlow53) + fRec97[1]);
			float fTemp139 = fConst3 * (fSlow53 + fRec97[0]);
			float fTemp140 = 1.0737418e+09f * (fTemp139 - std::rint(fTemp139));
			float fTemp141 = std::floor(fTemp140);
			int iTemp142 = faust_wrap_add(iRec98[1], static_cast<int>(16777216.0f * (fTemp140 - fTemp141)));
			iRec98[0] = ((iTemp0) ? 0 : iTemp142 & 16777215);
			iRec96[0] = ((iTemp0) ? 0 : (faust_wrap_add(faust_wrap_add(iRec96[1], static_cast<int>(fTemp141)), iTemp142 >> 24)) & 1073741823);
			int iTemp143 = std::max<int>(0, std::min<int>(static_cast<int>(0.00390625f * static_cast<float>(iRec96[0] >> 6)), 65535));
			fVec50[0] = fSlow54;
			fRec99[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec50[1] - fSlow54) + fRec99[1]);
			float fTemp144 = fSlow54 + fRec99[0];
			fVec51[0] = fSlow55;
			fRec101[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec51[1] - fSlow55) + fRec101[1]);
			float fTemp145 = fConst3 * (fSlow55 + fRec101[0]);
			float fTemp146 = 1.0737418e+09f * (fTemp145 - std::rint(fTemp145));
			float fTemp147 = std::floor(fTemp146);
			int iTemp148 = faust_wrap_add(iRec102[1], static_cast<int>(16777216.0f * (fTemp146 - fTemp147)));
			iRec102[0] = ((iTemp0) ? 0 : iTemp148 & 16777215);
			iRec100[0] = ((iTemp0) ? 0 : (faust_wrap_add(faust_wrap_add(iRec100[1], static_cast<int>(fTemp147)), iTemp148 >> 24)) & 1073741823);
			int iTemp149 = std::max<int>(0, std::min<int>(static_cast<int>(0.00390625f * static_cast<float>(iRec100[0] >> 6)), 65535));
			fVec52[0] = fSlow56;
			fRec103[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec52[1] - fSlow56) + fRec103[1]);
			float fTemp150 = fSlow56 + fRec103[0];
			fVec53[0] = fSlow57;
			fRec105[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec53[1] - fSlow57) + fRec105[1]);
			float fTemp151 = fConst3 * (fSlow57 + fRec105[0]);
			float fTemp152 = 1.0737418e+09f * (fTemp151 - std::rint(fTemp151));
			float fTemp153 = std::floor(fTemp152);
			int iTemp154 = faust_wrap_add(iRec106[1], static_cast<int>(16777216.0f * (fTemp152 - fTemp153)));
			iRec106[0] = ((iTemp0) ? 0 : iTemp154 & 16777215);
			iRec104[0] = ((iTemp0) ? 0 : (faust_wrap_add(faust_wrap_add(iRec104[1], static_cast<int>(fTemp153)), iTemp154 >> 24)) & 1073741823);
			int iTemp155 = std::max<int>(0, std::min<int>(static_cast<int>(0.00390625f * static_cast<float>(iRec104[0] >> 6)), 65535));
			fVec54[0] = fSlow58;
			fRec107[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec54[1] - fSlow58) + fRec107[1]);
			float fTemp156 = fSlow58 + fRec107[0];
			fVec55[0] = fSlow59;
			fRec109[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec55[1] - fSlow59) + fRec109[1]);
			float fTemp157 = fConst3 * (fSlow59 + fRec109[0]);
			float fTemp158 = 1.0737418e+09f * (fTemp157 - std::rint(fTemp157));
			float fTemp159 = std::floor(fTemp158);
			int iTemp160 = faust_wrap_add(iRec110[1], static_cast<int>(16777216.0f * (fTemp158 - fTemp159)));
			iRec110[0] = ((iTemp0) ? 0 : iTemp160 & 16777215);
			iRec108[0] = ((iTemp0) ? 0 : (faust_wrap_add(faust_wrap_add(iRec108[1], static_cast<int>(fTemp159)), iTemp160 >> 24)) & 1073741823);
			int iTemp161 = std::max<int>(0, std::min<int>(static_cast<int>(0.00390625f * static_cast<float>(iRec108[0] >> 6)), 65535));
			fVec56[0] = fSlow60;
			fRec111[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec56[1] - fSlow60) + fRec111[1]);
			float fTemp162 = fSlow60 + fRec111[0];
			fVec57[0] = fSlow61;
			fRec113[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec57[1] - fSlow61) + fRec113[1]);
			float fTemp163 = fConst3 * (fSlow61 + fRec113[0]);
			float fTemp164 = 1.0737418e+09f * (fTemp163 - std::rint(fTemp163));
			float fTemp165 = std::floor(fTemp164);
			int iTemp166 = faust_wrap_add(iRec114[1], static_cast<int>(16777216.0f * (fTemp164 - fTemp165)));
			iRec114[0] = ((iTemp0) ? 0 : iTemp166 & 16777215);
			iRec112[0] = ((iTemp0) ? 0 : (faust_wrap_add(faust_wrap_add(iRec112[1], static_cast<int>(fTemp165)), iTemp166 >> 24)) & 1073741823);
			int iTemp167 = std::max<int>(0, std::min<int>(static_cast<int>(0.00390625f * static_cast<float>(iRec112[0] >> 6)), 65535));
			fVec58[0] = fSlow62;
			fRec115[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec58[1] - fSlow62) + fRec115[1]);
			float fTemp168 = fSlow62 + fRec115[0];
			fVec59[0] = fSlow63;
			fRec117[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec59[1] - fSlow63) + fRec117[1]);
			float fTemp169 = fConst3 * (fSlow63 + fRec117[0]);
			float fTemp170 = 1.0737418e+09f * (fTemp169 - std::rint(fTemp169));
			float fTemp171 = std::floor(fTemp170);
			int iTemp172 = faust_wrap_add(iRec118[1], static_cast<int>(16777216.0f * (fTemp170 - fTemp171)));
			iRec118[0] = ((iTemp0) ? 0 : iTemp172 & 16777215);
			iRec116[0] = ((iTemp0) ? 0 : (faust_wrap_add(faust_wrap_add(iRec116[1], static_cast<int>(fTemp171)), iTemp172 >> 24)) & 1073741823);
			int iTemp173 = std::max<int>(0, std::min<int>(static_cast<int>(0.00390625f * static_cast<float>(iRec116[0] >> 6)), 65535));
			fVec60[0] = fSlow64;
			fRec119[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec60[1] - fSlow64) + fRec119[1]);
			float fTemp174 = fSlow64 + fRec119[0];
			fVec61[0] = fSlow65;
			fRec121[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec61[1] - fSlow65) + fRec121[1]);
			float fTemp175 = fConst3 * (fSlow65 + fRec121[0]);
			float fTemp176 = 1.0737418e+09f * (fTemp175 - std::rint(fTemp175));
			float fTemp177 = std::floor(fTemp176);
			int iTemp178 = faust_wrap_add(iRec122[1], static_cast<int>(16777216.0f * (fTemp176 - fTemp177)));
			iRec122[0] = ((iTemp0) ? 0 : iTemp178 & 16777215);
			iRec120[0] = ((iTemp0) ? 0 : (faust_wrap_add(faust_wrap_add(iRec120[1], static_cast<int>(fTemp177)), iTemp178 >> 24)) & 1073741823);
			int iTemp179 = std::max<int>(0, std::min<int>(static_cast<int>(0.00390625f * static_cast<float>(iRec120[0] >> 6)), 65535));
			fVec62[0] = fSlow66;
			fRec123[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec62[1] - fSlow66) + fRec123[1]);
			float fTemp180 = fSlow66 + fRec123[0];
			fVec63[0] = fSlow67;
			fRec125[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec63[1] - fSlow67) + fRec125[1]);
			float fTemp181 = fConst3 * (fSlow67 + fRec125[0]);
			float fTemp182 = 1.0737418e+09f * (fTemp181 - std::rint(fTemp181));
			float fTemp183 = std::floor(fTemp182);
			int iTemp184 = faust_wrap_add(iRec126[1], static_cast<int>(16777216.0f * (fTemp182 - fTemp183)));
			iRec126[0] = ((iTemp0) ? 0 : iTemp184 & 16777215);
			iRec124[0] = ((iTemp0) ? 0 : (faust_wrap_add(faust_wrap_add(iRec124[1], static_cast<int>(fTemp183)), iTemp184 >> 24)) & 1073741823);
			int iTemp185 = std::max<int>(0, std::min<int>(static_cast<int>(0.00390625f * static_cast<float>(iRec124[0] >> 6)), 65535));
			fVec64[0] = fSlow68;
			fRec127[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec64[1] - fSlow68) + fRec127[1]);
			float fTemp186 = fSlow68 + fRec127[0];
			fVec65[0] = fSlow69;
			fRec129[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec65[1] - fSlow69) + fRec129[1]);
			float fTemp187 = fConst3 * (fSlow69 + fRec129[0]);
			float fTemp188 = 1.0737418e+09f * (fTemp187 - std::rint(fTemp187));
			float fTemp189 = std::floor(fTemp188);
			int iTemp190 = faust_wrap_add(iRec130[1], static_cast<int>(16777216.0f * (fTemp188 - fTemp189)));
			iRec130[0] = ((iTemp0) ? 0 : iTemp190 & 16777215);
			iRec128[0] = ((iTemp0) ? 0 : (faust_wrap_add(faust_wrap_add(iRec128[1], static_cast<int>(fTemp189)), iTemp190 >> 24)) & 1073741823);
			int iTemp191 = std::max<int>(0, std::min<int>(static_cast<int>(0.00390625f * static_cast<float>(iRec128[0] >> 6)), 65535));
			fVec66[0] = fSlow70;
			fRec131[0] = fSlow7 * (std::min<float>(3.4028235e+38f, fVec66[1] - fSlow70) + fRec131[1]);
			float fTemp192 = fSlow70 + fRec131[0];
			float fTemp193 = fSlow5 * ((0.17418166f * ftbl0WifiAdditiveDspSIG0[iTemp5] - 0.98471355f * ftbl1WifiAdditiveDspSIG1[iTemp5]) * fTemp6 + (0.7646487f * ftbl1WifiAdditiveDspSIG1[iTemp11] - 0.6444473f * ftbl0WifiAdditiveDspSIG0[iTemp11]) * fTemp12 + (0.3039353f * ftbl0WifiAdditiveDspSIG0[iTemp17] - 0.9526927f * ftbl1WifiAdditiveDspSIG1[iTemp17]) * fTemp18 + (0.004878307f * ftbl1WifiAdditiveDspSIG1[iTemp23] + 0.9999881f * ftbl0WifiAdditiveDspSIG0[iTemp23]) * fTemp24 + (0.9777115f * ftbl0WifiAdditiveDspSIG0[iTemp29] - 0.20995279f * ftbl1WifiAdditiveDspSIG1[iTemp29]) * fTemp30 + (0.9280242f * ftbl1WifiAdditiveDspSIG1[iTemp35] + 0.37252f * ftbl0WifiAdditiveDspSIG0[iTemp35]) * fTemp36 + (0.32925552f * ftbl1WifiAdditiveDspSIG1[iTemp41] - 0.94424087f * ftbl0WifiAdditiveDspSIG0[iTemp41]) * fTemp42 + (0.20040375f * ftbl1WifiAdditiveDspSIG1[iTemp47] - 0.9797134f * ftbl0WifiAdditiveDspSIG0[iTemp47]) * fTemp48 + (0.9998096f * ftbl1WifiAdditiveDspSIG1[iTemp53] - 0.019512068f * ftbl0WifiAdditiveDspSIG0[iTemp53]) * fTemp54 + (0.32246614f * ftbl0WifiAdditiveDspSIG0[iTemp59] - 0.946581f * ftbl1WifiAdditiveDspSIG1[iTemp59]) * fTemp60 + (0.6629044f * ftbl1WifiAdditiveDspSIG1[iTemp65] + 0.7487041f * ftbl0WifiAdditiveDspSIG0[iTemp65]) * fTemp66 + (0.935116f * ftbl1WifiAdditiveDspSIG1[iTemp71] + 0.35434172f * ftbl0WifiAdditiveDspSIG0[iTemp71]) * fTemp72 + (0.20770022f * ftbl1WifiAdditiveDspSIG1[iTemp77] + 0.9781925f * ftbl0WifiAdditiveDspSIG0[iTemp77]) * fTemp78 + (0.043890223f * ftbl1WifiAdditiveDspSIG1[iTemp83] + 0.9990364f * ftbl0WifiAdditiveDspSIG0[iTemp83]) * fTemp84 + (0.7694313f * ftbl1WifiAdditiveDspSIG1[iTemp89] + 0.6387296f * ftbl0WifiAdditiveDspSIG0[iTemp89]) * fTemp90 + (0.22674695f * ftbl1WifiAdditiveDspSIG1[iTemp95] + 0.9739537f * ftbl0WifiAdditiveDspSIG0[iTemp95]) * fTemp96 + (0.6916111f * ftbl1WifiAdditiveDspSIG1[iTemp101] + 0.7222701f * ftbl0WifiAdditiveDspSIG0[iTemp101]) * fTemp102 + (0.9297304f * ftbl1WifiAdditiveDspSIG1[iTemp107] - 0.36824095f * ftbl0WifiAdditiveDspSIG0[iTemp107]) * fTemp108 + (0.99695545f * ftbl1WifiAdditiveDspSIG1[iTemp113] - 0.07797308f * ftbl0WifiAdditiveDspSIG0[iTemp113]) * fTemp114 + (0.9911056f * ftbl0WifiAdditiveDspSIG0[iTemp119] - 0.13307771f * ftbl1WifiAdditiveDspSIG1[iTemp119]) * fTemp120 + (0.25462705f * ftbl1WifiAdditiveDspSIG1[iTemp125] - 0.96703935f * ftbl0WifiAdditiveDspSIG0[iTemp125]) * fTemp126 + (0.10401554f * ftbl1WifiAdditiveDspSIG1[iTemp131] - 0.9945757f * ftbl0WifiAdditiveDspSIG0[iTemp131]) * fTemp132 + (0.121655226f * ftbl1WifiAdditiveDspSIG1[iTemp137] + 0.9925724f * ftbl0WifiAdditiveDspSIG0[iTemp137]) * fTemp138 + (0.90659326f * ftbl1WifiAdditiveDspSIG1[iTemp143] - 0.4220055f * ftbl0WifiAdditiveDspSIG0[iTemp143]) * fTemp144 + (0.6697737f * ftbl1WifiAdditiveDspSIG1[iTemp149] - 0.7425653f * ftbl0WifiAdditiveDspSIG0[iTemp149]) * fTemp150 - ((0.73736894f * ftbl1WifiAdditiveDspSIG1[iTemp155] + 0.67549026f * ftbl0WifiAdditiveDspSIG0[iTemp155]) * fTemp156 + (0.9243456f * ftbl1WifiAdditiveDspSIG1[iTemp161] + 0.38155627f * ftbl0WifiAdditiveDspSIG0[iTemp161]) * fTemp162 + (0.94262344f * ftbl1WifiAdditiveDspSIG1[iTemp167] + 0.3338579f * ftbl0WifiAdditiveDspSIG0[iTemp167]) * fTemp168 + (0.7631625f * ftbl1WifiAdditiveDspSIG1[iTemp173] + 0.6462067f * ftbl0WifiAdditiveDspSIG0[iTemp173]) * fTemp174 + (0.94508547f * ftbl1WifiAdditiveDspSIG1[iTemp179] + 0.32682332f * ftbl0WifiAdditiveDspSIG0[iTemp179]) * fTemp180 + (0.9571175f * ftbl1WifiAdditiveDspSIG1[iTemp185] + 0.28969997f * ftbl0WifiAdditiveDspSIG0[iTemp185]) * fTemp186 + (0.970662f * ftbl1WifiAdditiveDspSIG1[iTemp191] + 0.24044798f * ftbl0WifiAdditiveDspSIG0[iTemp191]) * fTemp192)) * std::min<float>(fSlow71 / std::sqrt(1e-08f + WifiAdditiveDsp_faustpower2_f(fTemp156) + WifiAdditiveDsp_faustpower2_f(fTemp6) + WifiAdditiveDsp_faustpower2_f(fTemp162) + WifiAdditiveDsp_faustpower2_f(fTemp12) + WifiAdditiveDsp_faustpower2_f(fTemp18) + WifiAdditiveDsp_faustpower2_f(fTemp24) + WifiAdditiveDsp_faustpower2_f(fTemp30) + WifiAdditiveDsp_faustpower2_f(fTemp168) + WifiAdditiveDsp_faustpower2_f(fTemp36) + WifiAdditiveDsp_faustpower2_f(fTemp42) + WifiAdditiveDsp_faustpower2_f(fTemp48) + WifiAdditiveDsp_faustpower2_f(fTemp54) + WifiAdditiveDsp_faustpower2_f(fTemp60) + WifiAdditiveDsp_faustpower2_f(fTemp66) + WifiAdditiveDsp_faustpower2_f(fTemp72) + WifiAdditiveDsp_faustpower2_f(fTemp78) + WifiAdditiveDsp_faustpower2_f(fTemp174) + WifiAdditiveDsp_faustpower2_f(fTemp84) + WifiAdditiveDsp_faustpower2_f(fTemp90) + WifiAdditiveDsp_faustpower2_f(fTemp96) + WifiAdditiveDsp_faustpower2_f(fTemp180) + WifiAdditiveDsp_faustpower2_f(fTemp102) + WifiAdditiveDsp_faustpower2_f(fTemp108) + WifiAdditiveDsp_faustpower2_f(fTemp114) + WifiAdditiveDsp_faustpower2_f(fTemp120) + WifiAdditiveDsp_faustpower2_f(fTemp126) + WifiAdditiveDsp_faustpower2_f(fTemp186) + WifiAdditiveDsp_faustpower2_f(fTemp192) + WifiAdditiveDsp_faustpower2_f(fTemp132) + WifiAdditiveDsp_faustpower2_f(fTemp138) + WifiAdditiveDsp_faustpower2_f(fTemp144) + WifiAdditiveDsp_faustpower2_f(fTemp150)), 4.0f) - (fSlow2 * fRec0[1] + fRec1[1]);
			fRec0[0] = fRec0[1] + fSlow4 * fTemp193;
			float fTemp194 = fRec0[1] + fSlow3 * fTemp193;
			fRec1[0] = fRec1[1] + fSlow72 * fTemp194;
			output0[i0] = static_cast<FAUSTFLOAT>(fSlow0 * (fRec1[1] + fSlow1 * fTemp194));
			iVec0[1] = iVec0[0];
			fVec2[1] = fVec2[0];
			fRec4[1] = fRec4[0];
			iRec5[1] = iRec5[0];
			iRec3[1] = iRec3[0];
			fVec4[1] = fVec4[0];
			fRec7[1] = fRec7[0];
			fVec5[1] = fVec5[0];
			fRec9[1] = fRec9[0];
			iRec10[1] = iRec10[0];
			iRec8[1] = iRec8[0];
			fVec6[1] = fVec6[0];
			fRec11[1] = fRec11[0];
			fVec7[1] = fVec7[0];
			fRec13[1] = fRec13[0];
			iRec14[1] = iRec14[0];
			iRec12[1] = iRec12[0];
			fVec8[1] = fVec8[0];
			fRec15[1] = fRec15[0];
			fVec9[1] = fVec9[0];
			fRec17[1] = fRec17[0];
			iRec18[1] = iRec18[0];
			iRec16[1] = iRec16[0];
			fVec10[1] = fVec10[0];
			fRec19[1] = fRec19[0];
			fVec11[1] = fVec11[0];
			fRec21[1] = fRec21[0];
			iRec22[1] = iRec22[0];
			iRec20[1] = iRec20[0];
			fVec12[1] = fVec12[0];
			fRec23[1] = fRec23[0];
			fVec13[1] = fVec13[0];
			fRec25[1] = fRec25[0];
			iRec26[1] = iRec26[0];
			iRec24[1] = iRec24[0];
			fVec14[1] = fVec14[0];
			fRec27[1] = fRec27[0];
			fVec15[1] = fVec15[0];
			fRec29[1] = fRec29[0];
			iRec30[1] = iRec30[0];
			iRec28[1] = iRec28[0];
			fVec16[1] = fVec16[0];
			fRec31[1] = fRec31[0];
			fVec17[1] = fVec17[0];
			fRec33[1] = fRec33[0];
			iRec34[1] = iRec34[0];
			iRec32[1] = iRec32[0];
			fVec18[1] = fVec18[0];
			fRec35[1] = fRec35[0];
			fVec19[1] = fVec19[0];
			fRec37[1] = fRec37[0];
			iRec38[1] = iRec38[0];
			iRec36[1] = iRec36[0];
			fVec20[1] = fVec20[0];
			fRec39[1] = fRec39[0];
			fVec21[1] = fVec21[0];
			fRec41[1] = fRec41[0];
			iRec42[1] = iRec42[0];
			iRec40[1] = iRec40[0];
			fVec22[1] = fVec22[0];
			fRec43[1] = fRec43[0];
			fVec23[1] = fVec23[0];
			fRec45[1] = fRec45[0];
			iRec46[1] = iRec46[0];
			iRec44[1] = iRec44[0];
			fVec24[1] = fVec24[0];
			fRec47[1] = fRec47[0];
			fVec25[1] = fVec25[0];
			fRec49[1] = fRec49[0];
			iRec50[1] = iRec50[0];
			iRec48[1] = iRec48[0];
			fVec26[1] = fVec26[0];
			fRec51[1] = fRec51[0];
			fVec27[1] = fVec27[0];
			fRec53[1] = fRec53[0];
			iRec54[1] = iRec54[0];
			iRec52[1] = iRec52[0];
			fVec28[1] = fVec28[0];
			fRec55[1] = fRec55[0];
			fVec29[1] = fVec29[0];
			fRec57[1] = fRec57[0];
			iRec58[1] = iRec58[0];
			iRec56[1] = iRec56[0];
			fVec30[1] = fVec30[0];
			fRec59[1] = fRec59[0];
			fVec31[1] = fVec31[0];
			fRec61[1] = fRec61[0];
			iRec62[1] = iRec62[0];
			iRec60[1] = iRec60[0];
			fVec32[1] = fVec32[0];
			fRec63[1] = fRec63[0];
			fVec33[1] = fVec33[0];
			fRec65[1] = fRec65[0];
			iRec66[1] = iRec66[0];
			iRec64[1] = iRec64[0];
			fVec34[1] = fVec34[0];
			fRec67[1] = fRec67[0];
			fVec35[1] = fVec35[0];
			fRec69[1] = fRec69[0];
			iRec70[1] = iRec70[0];
			iRec68[1] = iRec68[0];
			fVec36[1] = fVec36[0];
			fRec71[1] = fRec71[0];
			fVec37[1] = fVec37[0];
			fRec73[1] = fRec73[0];
			iRec74[1] = iRec74[0];
			iRec72[1] = iRec72[0];
			fVec38[1] = fVec38[0];
			fRec75[1] = fRec75[0];
			fVec39[1] = fVec39[0];
			fRec77[1] = fRec77[0];
			iRec78[1] = iRec78[0];
			iRec76[1] = iRec76[0];
			fVec40[1] = fVec40[0];
			fRec79[1] = fRec79[0];
			fVec41[1] = fVec41[0];
			fRec81[1] = fRec81[0];
			iRec82[1] = iRec82[0];
			iRec80[1] = iRec80[0];
			fVec42[1] = fVec42[0];
			fRec83[1] = fRec83[0];
			fVec43[1] = fVec43[0];
			fRec85[1] = fRec85[0];
			iRec86[1] = iRec86[0];
			iRec84[1] = iRec84[0];
			fVec44[1] = fVec44[0];
			fRec87[1] = fRec87[0];
			fVec45[1] = fVec45[0];
			fRec89[1] = fRec89[0];
			iRec90[1] = iRec90[0];
			iRec88[1] = iRec88[0];
			fVec46[1] = fVec46[0];
			fRec91[1] = fRec91[0];
			fVec47[1] = fVec47[0];
			fRec93[1] = fRec93[0];
			iRec94[1] = iRec94[0];
			iRec92[1] = iRec92[0];
			fVec48[1] = fVec48[0];
			fRec95[1] = fRec95[0];
			fVec49[1] = fVec49[0];
			fRec97[1] = fRec97[0];
			iRec98[1] = iRec98[0];
			iRec96[1] = iRec96[0];
			fVec50[1] = fVec50[0];
			fRec99[1] = fRec99[0];
			fVec51[1] = fVec51[0];
			fRec101[1] = fRec101[0];
			iRec102[1] = iRec102[0];
			iRec100[1] = iRec100[0];
			fVec52[1] = fVec52[0];
			fRec103[1] = fRec103[0];
			fVec53[1] = fVec53[0];
			fRec105[1] = fRec105[0];
			iRec106[1] = iRec106[0];
			iRec104[1] = iRec104[0];
			fVec54[1] = fVec54[0];
			fRec107[1] = fRec107[0];
			fVec55[1] = fVec55[0];
			fRec109[1] = fRec109[0];
			iRec110[1] = iRec110[0];
			iRec108[1] = iRec108[0];
			fVec56[1] = fVec56[0];
			fRec111[1] = fRec111[0];
			fVec57[1] = fVec57[0];
			fRec113[1] = fRec113[0];
			iRec114[1] = iRec114[0];
			iRec112[1] = iRec112[0];
			fVec58[1] = fVec58[0];
			fRec115[1] = fRec115[0];
			fVec59[1] = fVec59[0];
			fRec117[1] = fRec117[0];
			iRec118[1] = iRec118[0];
			iRec116[1] = iRec116[0];
			fVec60[1] = fVec60[0];
			fRec119[1] = fRec119[0];
			fVec61[1] = fVec61[0];
			fRec121[1] = fRec121[0];
			iRec122[1] = iRec122[0];
			iRec120[1] = iRec120[0];
			fVec62[1] = fVec62[0];
			fRec123[1] = fRec123[0];
			fVec63[1] = fVec63[0];
			fRec125[1] = fRec125[0];
			iRec126[1] = iRec126[0];
			iRec124[1] = iRec124[0];
			fVec64[1] = fVec64[0];
			fRec127[1] = fRec127[0];
			fVec65[1] = fVec65[0];
			fRec129[1] = fRec129[0];
			iRec130[1] = iRec130[0];
			iRec128[1] = iRec128[0];
			fVec66[1] = fVec66[0];
			fRec131[1] = fRec131[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
		}
	}

};

#endif
