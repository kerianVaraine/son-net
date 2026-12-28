declare name "cell_pulsar";
declare version "0.1";
declare author "son-net spike";
declare description "Pulsar/formant drone for cellular RATs. Raised-cosine glottal pulse train at f0 drives three parallel modal formant resonators, plus band-passed noise breath.";

import("stdfaust.lib");

// ---------------- controls (host sets these by name via UI zones) ----------------
f0     = hslider("f0[unit:Hz]", 73, 40, 200, 0.01);                 // pulse-train pitch
ff1    = hslider("formant1_freq[unit:Hz]", 730, 150, 1200, 0.1);    // F1
ff2    = hslider("formant2_freq[unit:Hz]", 1090, 400, 3000, 0.1);   // F2
ff3    = hslider("formant3_freq[unit:Hz]", 2440, 1000, 4200, 0.1);  // F3
fg1    = hslider("formant1_gain", 1.0, 0, 1, 0.001);
fg2    = hslider("formant2_gain", 0.55, 0, 1, 0.001);
fg3    = hslider("formant3_gain", 0.25, 0, 1, 0.001);
q      = hslider("q", 10, 1, 40, 0.01);                             // formant Q (shared)
noiseMix = hslider("noiseMix", 0.15, 0, 1, 0.001);                  // breath amount
gain   = hslider("gain", 0.7, 0, 1, 0.001);                         // output level

// ---------------- excitation: raised-cosine pulse train ----------------
// One Hann-shaped pulse of width `pulseWidth` of the period (open quotient 9%),
// DC removed. Value and slope are zero at both pulse edges, so the spectrum rolls off
// fast (~1/n^3) and naive-form aliasing stays negligible at f0 40-200 Hz, while still
// putting energy through F3 near 2.4-3 kHz. Reads as a soft glottal/pulsar buzz.
pulseWidth = 0.09;
phase = os.lf_sawpos(f0);
w = phase / pulseWidth;
glottal = (w < 1) * 0.5 * (1 - cos(2 * ma.PI * w)) - pulseWidth * 0.5;

// ---------------- formant bank: 3 parallel pm.modeFilter resonators ----------------
// Mode filter t60 (s) for poles at radius r = 0.001^(1/(t60*SR)):
//   r = exp(-pi*B/SR) with bandwidth B = f/Q  =>  t60 = ln(1000)*Q/(pi*f).
maxF = 0.42 * ma.SR;
t60(f) = max(0.0005, 2.1972246 * max(q, 0.1) / (ma.PI * max(f, 1)));   // ln(1000)/pi = 2.1972246
// Resonant peak gain of that mode for a sinusoid at its centre is 1/(1-r) = q*SR/(pi*f),
// which would make low formants (and high Q) far louder than high ones. Divide it out so
// formant gains are comparable across formants and Q.
norm(f) = ma.PI * max(f, 1) / (max(q, 0.1) * ma.SR);
m1 = pm.modeFilter(min(ff1, maxF), t60(ff1), fg1) : *(norm(ff1) * 5.0);
m2 = pm.modeFilter(min(ff2, maxF), t60(ff2), fg2) : *(norm(ff2) * 5.0);
m3 = pm.modeFilter(min(ff3, maxF), t60(ff3), fg3) : *(norm(ff3) * 5.0);
vowel = glottal <: m1, m2, m3 :> _;

// ---------------- breath: filtered noise, independent of the pulse train ----------------
// (500-3500 Hz band; at noiseMix=0.15 it sits well under the formant tone, at 1.0 it is obvious)
breath = no.noise : fi.bandpass(2, 500, 3500);

// breathScale chosen so noiseMix=0.15 is a light breath (~14 dB under the tone) and
// noiseMix=1.0 is a clear wash that still stays below full scale together with the tone.
breathScale = 0.9;
process = (vowel + breath * (noiseMix * breathScale)) * gain;
