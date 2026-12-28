declare name "cell_pulsar_v3";
declare version "0.3";
declare author "son-net spike";
declare description "Pulsar/formant drone v3: copy of v2 with exciter default fixed to 2 (near-additive sine fundamental + softly driven formant resonators, the least static). Lower pitch / transposed formants are set by host params (f0, formant*_freq). Three exciters: (0) wide raised-cosine pulse train into 3 formant resonators, (1) granular windowed-sine grains at the formant frequencies repeating at f0, (2) sine fundamental + formant resonators softly driven near-additive. Lower-Q formants, breath off by default, gentle post lowpass.";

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

// ---------------- formant bank helpers (same normalisation as v1) ----------------
// pm.modeFilter t60 (s) for poles at r = 0.001^(1/(t60*SR)); t60 = ln(1000)*Q/(pi*f).
// Its peak gain for a sinusoid at centre is 1/(1-r) = Q*SR/(pi*f); divide it out so
// formant gains mean the same level across formants and Q.
maxF = 0.42 * ma.SR;
t60(f) = max(0.0005, 2.1972246 * max(q, 0.1) / (ma.PI * max(f, 1)));   // ln(1000)/pi = 2.1972246
norm(f) = ma.PI * max(f, 1) / (max(q, 0.1) * ma.SR);
m1 = pm.modeFilter(min(ff1, maxF), t60(ff1), fg1) : *(norm(ff1) * 5.0);
m2 = pm.modeFilter(min(ff2, maxF), t60(ff2), fg2) : *(norm(ff2) * 5.0);
m3 = pm.modeFilter(min(ff3, maxF), t60(ff3), fg3) : *(norm(ff3) * 5.0);

// ---------------- shared f0 phase ----------------
phase = os.lf_sawpos(f0);

// ---------------- exciter 0: wide raised-cosine pulse train ----------------
// 40 % duty pulse: flat top (1) with raised-cosine transitions of width e = min(0.05, pw/2)
// at both edges, DC removed. At pw = 0.09 this reduces exactly to v1's Hann bump.
// Raised-cosine transitions (rather than one full-width sin^2 bump over the 40 % window)
// are deliberate: a 0.40-period Hann bump has spectrum zeros at f*pw_in_periods = 2,3,4...
// and at f0 = 73 Hz the formant harmonics 730 Hz (10*f0, f*pw = 4) and 1090 Hz (15*f0,
// f*pw = 6) sit exactly on zeros -> the formant bank is not excited at all (measured: ah
// peak 0.077, dominant 146 Hz, centroid 232 Hz). With ~0.05-period transitions the pulse
// stays wide (40 % duty) and C1-smooth at its edges while still putting lines at the
// formants (see NOTES.md §7 static diagnosis for the measured formant balance).
// Unit pulse height, same peak scale as v1's 9 % bump.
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
// active-window sum directly as winAt(age) over ages ph and ph+1. Window sum W(ph) is
// continuous across the period wrap (at ph=0 the previous grain takes over at 0.75).
// No resonators and no broadband excitation -> clean formant sidebands spaced f0 apart.
grainLen = 1.5;
winAt(x) = (x < 1) * 0.5 * (1 - cos(2 * ma.PI * x));
gW = winAt(phase / grainLen) + winAt((phase + 1) / grainLen);
grainCarrier = os.osc(f0) * 0.35 + os.osc(ff1) * fg1 + os.osc(ff2) * fg2 + os.osc(ff3) * fg3;
grainScale = 0.45;
// The grain window W(ph) is not symmetric around half a period, so sidebands whose carrier
// is an exact multiple of f0 (the 0.35 fundamental, and ah's F1 = 10*f0) get a small DC
// term (~-43 dBFS here). A 20 Hz 1st-order highpass blocks that DC / subsonic drift.
vB = (grainCarrier * gW * grainScale) : fi.highpass(1, 20);

// ---------------- exciter 2: sine fundamental + softly driven formant resonators ----------------
// Near-additive and the least static: a sine at f0 plus each resonator driven at its own
// centre frequency by a tiny sine (cDrive). Because each mode filter is driven at resonance
// and peak-gain normalised, the steady formant component is cDrive*5*fg = 0.35*fg, purely
// sinusoidal (no intermodulation, no noise). 0.35 sine fundamental + 0.07 soft drive:
// worst-case peak bound with all gains = 1 stays below 1.0 at gain 0.7.
cDrive = 0.07;
cFund = 0.35;
c1 = (os.osc(ff1) * cDrive) : m1;
c2 = (os.osc(ff2) * cDrive) : m2;
c3 = (os.osc(ff3) * cDrive) : m3;
vC = os.osc(f0) * cFund + c1 + c2 + c3;

// ---------------- exciter select (all branches finite for every control value) ----------------
vowel = select2(exciter < 0.5, select2(exciter < 1.5, vC, vB), vA);

// ---------------- breath (independent band-passed noise; default off) ----------------
breath = no.noise : fi.bandpass(2, 500, 3500);
breathScale = 0.9;

// ---------------- gentle post lowpass ----------------
lpHz = min(outLP, 0.45 * ma.SR);
process = ((vowel + breath * (noiseMix * breathScale)) * gain) : fi.lowpass(2, lpHz);
