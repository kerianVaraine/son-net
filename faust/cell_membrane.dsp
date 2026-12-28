declare name "cell_membrane";
declare version "0.2";
declare author "son-net spike";
declare description "Struck circular membrane for cellular backdrop. Six clamped-membrane modes (Bessel-zero ratios 1 / 1.593 / 2.136 / 2.295 / 2.653 / 2.917) resonator bank excited by a short band-limited noise burst on the rising edge of gate; long decays, 55-240 Hz fundamental (v3: freq max raised 140 -> 240 for higher-pitch renders; DSP unchanged).";

import("stdfaust.lib");

// ---------------- controls (same names/roles as ble_bar for the host wrapper) ----------------
freq       = hslider("freq[unit:Hz]", 73, 55, 240, 0.01);       // fundamental membrane mode (Hz); v3 max 240 (was 140)
decay      = hslider("decay[unit:s]", 2.5, 0.1, 8.0, 0.001);    // fundamental T60 in seconds
brightness = hslider("brightness", 0.6, 0, 1, 0.001);           // upper-mode gain + strike cutoff
gate       = hslider("gate", 0, 0, 1, 1);                       // strike trigger (rising edge, any gate length)
gain       = hslider("gain", 0.8, 0, 1, 0.001);                 // output level

// ---------------- mode table: ideal clamped circular membrane ----------------
// For a membrane clamped at r = R, the transverse modes are J_m(j_{m,n} r/R) with
// angular frequency w_{m,n} = (j_{m,n}/R) * sqrt(T/sigma), so every mode frequency is
// (j_{m,n} / j_{0,1}) * f11. Source for the Bessel zeros: Abramowitz & Stegun table 9.5
// (j_{0,1}=2.4048, j_{1,1}=3.8317, j_{2,1}=5.1356, j_{0,2}=5.5201, j_{3,1}=6.3802,
// j_{1,2}=7.0156); the resulting ratio set 1, 1.593, 2.136, 2.295, 2.653, 2.917 ...
// is the standard circular-membrane overtone series (Fletcher & Rossing, The Physics of
// Musical Instruments, ch. 3 "Vibrations of membranes"; also Wikipedia "Vibrations of a
// circular membrane"). Unlike a bar (1:2.756:5.40...) or a marimba bar (1:4:10) the
// membrane overtones are dense and inharmonic -> drum/membrane thud rather than pitch.
// Higher modes damp/radiate faster (T60 factors), and brightness opens them progressively
// via gain = base * brightness^k (fundamental k = 0).
r1 = 1.000;   b1 = 1.00;   d1 = 1.00;
r2 = 1.593;   b2 = 0.55;   d2 = 0.80;   k2 = 1.0;
r3 = 2.136;   b3 = 0.38;   d3 = 0.65;   k3 = 1.5;
r4 = 2.295;   b4 = 0.30;   d4 = 0.55;   k4 = 2.0;
r5 = 2.653;   b5 = 0.20;   d5 = 0.45;   k5 = 2.5;
r6 = 2.917;   b6 = 0.13;   d6 = 0.38;   k6 = 2.5;

maxF = 0.45 * ma.SR;   // mode frequencies clamp below Nyquist at any host sample rate
mf(r) = min(freq * r, maxF);

// ---------------- exciter: gate rising-edge noise burst (like ble_bar) ----------------
// 1-sample trigger -> exponentially decaying burst envelope (T60 = 10 ms, a soft drum
// mallet rather than a 6 ms bar click). White noise HP 25 Hz (no DC) -> LP strike cutoff
// rising with brightness: 400 + 4000*brightness^2 Hz.
trigger = gate > gate';
burstT60 = 0.010;
burstCoef = exp(-6.9078 / (burstT60 * ma.SR));   // 6.9078 = ln(1000)
burst = trigger : + ~ *(burstCoef);
strikeCutoff = 400 + 4000 * brightness * brightness;
exc = no.noise : fi.highpass(2, 25) : fi.lowpass(2, strikeCutoff) : *(burst) : *(0.5);

// ---------------- modal bank + output ----------------
modeScale = 0.13;   // measured: peak 0.52 at gain 0.8, freq 73 Hz, T60 2.5 s; peak 0.95 at brightness 1.0 / 55 Hz; headroom for noise-realisation spread
modes = exc <:
    pm.modeFilter(mf(r1), max(decay * d1, 0.01), b1)
  , pm.modeFilter(mf(r2), max(decay * d2, 0.01), b2 * brightness ^ k2)
  , pm.modeFilter(mf(r3), max(decay * d3, 0.01), b3 * brightness ^ k3)
  , pm.modeFilter(mf(r4), max(decay * d4, 0.01), b4 * brightness ^ k4)
  , pm.modeFilter(mf(r5), max(decay * d5, 0.01), b5 * brightness ^ k5)
  , pm.modeFilter(mf(r6), max(decay * d6, 0.01), b6 * brightness ^ k6)
  :> *(modeScale);

process = modes : *(gain);
