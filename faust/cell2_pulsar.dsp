declare name "cell2_pulsar";
declare version "0.4";
declare author "son-net spike";
declare description "Desktop sequence variant of cell_pulsar_v3: exciter 2 (near-additive sine fundamental + softly driven formant resonators) with in-DSP one-pole smoothing (si.smooth, tau = smooth seconds, default 1.5 s) on f0, formant frequencies, formant gains and output gain so tower changes glide instead of stepping. Three exciters: (0) wide raised-cosine pulse train into 3 formant resonators, (1) granular windowed-sine grains at the formant frequencies repeating at f0, (2) sine fundamental + formant resonators softly driven near-additive (default). Source: cell_pulsar_v3.dsp; only control smoothing added. NOTE: if adopted in a host that already glides these params (faust_engine.cpp kPulsarSmoothTau = 1.5 s), use smooth ~0.01 there (or remove the host glide) or the two one-poles cascade (effective tau ~3 s).";

import("stdfaust.lib");

// ---------------- controls (host sets these by name via UI zones) ----------------
f0     = hslider("f0[unit:Hz]", 73, 40, 200, 0.01);                 // repetition pitch
ff1    = hslider("formant1_freq[unit:Hz]", 730, 150, 1200, 0.1);    // F1
ff2    = hslider("formant2_freq[unit:Hz]", 1090, 400, 3000, 0.1);   // F2
ff3    = hslider("formant3_freq[unit:Hz]", 2440, 1000, 4200, 0.1);  // F3
fg1    = hslider("formant1_gain", 1.0, 0, 1, 0.001);
fg2    = hslider("formant2_gain", 0.55, 0, 1, 0.001);
fg3    = hslider("formant3_gain", 0.25, 0, 1, 0.001);
q      = hslider("q", 5, 1, 40, 0.01);                              // formant Q (shared), lowered preset
noiseMix = hslider("noiseMix", 0, 0, 1, 0.001);                     // breath amount (off by default in v2)
gain   = hslider("gain", 0.7, 0, 1, 0.001);                         // output level
exciter = hslider("exciter", 2, 0, 2, 1);                           // 0 = wide pulse, 1 = granular, 2 = near-additive
pulseWidth = hslider("pulseWidth", 0.40, 0.05, 0.60, 0.001);        // duty of exciter 0 (~40 %)
outLP  = hslider("outLP[unit:Hz]", 1200, 300, 12000, 1);            // gentle post lowpass
smooth = hslider("smooth[unit:s]", 1.5, 0.01, 10, 0.01);            // one-pole tau for f0/formants/gains/gain glides

// ---------------- in-DSP control smoothing (same idiom as wifi_additive.dsp) ----------------
// y[n] = (1-p)*x[n] + p*y[n-1], p = exp(-1/(tau*SR)). State starts at 0: at t=0 all smoothed
// controls ramp from 0 to the control values, so clamp the frequencies to safe floors (input
// floors follow the host clamps: f0 30, F1 100, F2 300, F3 800 Hz; the floors only matter during
// that startup ramp, since gain also ramps up from 0). Formant gains and output gain start at 0
// (fade-in from silence). The formant bank's t60/norm use the same smoothed frequencies so the
// level normalisation stays consistent while the vowel morphs.
pSm = ba.tau2pole(max(smooth, 0.001));
f0s  = max(30, f0  : si.smooth(pSm));
ff1s = max(100, ff1 : si.smooth(pSm));
ff2s = max(300, ff2 : si.smooth(pSm));
ff3s = max(800, ff3 : si.smooth(pSm));
fg1s = max(0, fg1 : si.smooth(pSm));
fg2s = max(0, fg2 : si.smooth(pSm));
fg3s = max(0, fg3 : si.smooth(pSm));
gainS = max(0, gain : si.smooth(pSm));

// ---------------- formant bank helpers (same normalisation as v1) ----------------
// pm.modeFilter t60 (s) for poles at r = 0.001^(1/(t60*SR)); t60 = ln(1000)*Q/(pi*f).
// Its peak gain for a sinusoid at centre is 1/(1-r) = Q*SR/(pi*f); divide it out so
// formant gains mean the same level across formants and Q.
maxF = 0.42 * ma.SR;
t60(f) = max(0.0005, 2.1972246 * max(q, 0.1) / (ma.PI * max(f, 1)));   // ln(1000)/pi = 2.1972246
norm(f) = ma.PI * max(f, 1) / (max(q, 0.1) * ma.SR);
m1 = pm.modeFilter(min(ff1s, maxF), t60(ff1s), fg1s) : *(norm(ff1s) * 5.0);
m2 = pm.modeFilter(min(ff2s, maxF), t60(ff2s), fg2s) : *(norm(ff2s) * 5.0);
m3 = pm.modeFilter(min(ff3s, maxF), t60(ff3s), fg3s) : *(norm(ff3s) * 5.0);

// ---------------- shared f0 phase ----------------
phase = os.lf_sawpos(f0s);

// ---------------- exciter 0: wide raised-cosine pulse train ----------------
// 40 % duty pulse: flat top (1) with raised-cosine transitions of width e = min(0.05, pw/2)
// at both edges, DC removed. At pw = 0.09 this reduces exactly to v1's Hann bump.
// (Kept for selector compatibility; default is exciter 2.)
pw = min(0.60, max(0.05, pulseWidth));
e = min(0.05, pw * 0.5);
rise = 0.5 * (1 - cos(ma.PI * phase / e));
fall = 0.5 * (1 - cos(ma.PI * (pw - phase) / e));
flat = (phase >= e) * (phase <= pw - e);
pulse = (phase < e) * rise + flat + (phase > pw - e) * (phase < pw) * fall;
glottal = pulse - (pw - e);            // DC removal: mean of pulse = pw - e
excA = glottal;
vA = excA <: m1, m2, m3 :> _;

// ---------------- exciter 1: granular windowed-sine pulsar (direct synthesis) ----------------
// Per formant (and a soft fundamental): a sine at that frequency is multiplied by a
// train of raised-cosine (Hann) grain windows. A grain starts every f0 period and lasts
// grainLen = 1.5 periods, so the current grain plus the previous one overlap; write the
// active-window sum directly as winAt(age) over ages ph and ph+1.
grainLen = 1.5;
winAt(x) = (x < 1) * 0.5 * (1 - cos(2 * ma.PI * x));
gW = winAt(phase / grainLen) + winAt((phase + 1) / grainLen);
grainCarrier = os.osc(f0s) * 0.35 + os.osc(ff1s) * fg1s + os.osc(ff2s) * fg2s + os.osc(ff3s) * fg3s;
grainScale = 0.45;
vB = (grainCarrier * gW * grainScale) : fi.highpass(1, 20);

// ---------------- exciter 2: sine fundamental + softly driven formant resonators ----------------
// Near-additive and the least static: a sine at f0 plus each resonator driven at its own
// centre frequency by a tiny sine (cDrive). Because each mode filter is driven at resonance
// and peak-gain normalised, the steady formant component is cDrive*5*fg = 0.35*fg, purely
// sinusoidal (no intermodulation, no noise). 0.35 sine fundamental + 0.07 soft drive:
// worst-case peak bound with all gains = 1 stays below 1.0 at gain 0.7.
cDrive = 0.07;
cFund = 0.35;
c1 = (os.osc(ff1s) * cDrive) : m1;
c2 = (os.osc(ff2s) * cDrive) : m2;
c3 = (os.osc(ff3s) * cDrive) : m3;
vC = os.osc(f0s) * cFund + c1 + c2 + c3;

// ---------------- exciter select (all branches finite for every control value) ----------------
vowel = select2(exciter < 0.5, select2(exciter < 1.5, vC, vB), vA);

// ---------------- breath (independent band-passed noise; default off) ----------------
breath = no.noise : fi.bandpass(2, 500, 3500);
breathScale = 0.9;

// ---------------- gentle post lowpass ----------------
lpHz = min(outLP, 0.45 * ma.SR);
process = ((vowel + breath * (noiseMix * breathScale)) * gainS) : fi.lowpass(2, lpHz);
