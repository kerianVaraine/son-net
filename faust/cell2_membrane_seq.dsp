declare name "cell2_membrane_seq";
declare version "0.1";
declare author "son-net spike";
declare description "Desktop tower-scenario membrane sequence: same 6-mode clamped circular-membrane bank (Bessel-zero ratios 1/1.593/2.136/2.295/2.653/2.917) and gate-edge noise-burst exciter as cell_membrane.dsp, with an internal 20 s sparse strike schedule: 0.8 / 4.3 / 7.8 s at freqA (tower A, raw strength 0.25) then 11.3 / 14.8 / 18.3 s at freqB (tower B, raw strength 0.6; tower change at 11 s), 3.5 s spacing, 20 ms gate pulses, decay 2.5 s T60, brightness 0.6. gainA/gainB are the effective membrane output scalings at the new cell staging levels: strength01=((rssi+120)/60)^0.6, L=clamp(strength01*1.3,0,1), voice velocity=L, trim=1.3, effective gain=0.8*L*1.3 -> 0.58849 at raw 0.25 and 0.99510 at raw 0.60. Strike offsets chosen so the six noise-burst realisations are representative (per-strike peak 0.18-0.50, max 0.50); see NOTES-cell.md (membrane noise-realisation spread).";

import("stdfaust.lib");

// ---------------- controls ----------------
freqA      = hslider("freqA[unit:Hz]", 147, 55, 240, 0.01);     // tower A fundamental (strike group 1)
freqB      = hslider("freqB[unit:Hz]", 196, 55, 240, 0.01);     // tower B fundamental (strike group 2)
decay      = hslider("decay[unit:s]", 2.5, 0.1, 8.0, 0.001);    // fundamental T60 in seconds
brightness = hslider("brightness", 0.6, 0, 1, 0.001);           // upper-mode gain + strike cutoff
gainA      = hslider("gainA", 0.58849, 0, 1, 0.00001);          // effective gain at raw strength 0.25
gainB      = hslider("gainB", 0.99510, 0, 1, 0.00001);          // effective gain at raw strength 0.60

// ---------------- internal 20 s sparse strike schedule ----------------
// t = seconds since stream start (ba.time counts 0,1,2,... samples; /ma.SR gives exact
// frame indices at 44.1 kHz: 0.8 s = 35280, 4.3 s = 189630, 7.8 s = 343980, 11.3 s =
// 498330, 14.8 s = 652680, 18.3 s = 807030). 3.5 s spacing, tower change at t = 11 s.
// The offsets were picked (0.02 s grid, 3.4/3.5/3.6 s spacing) so the six noise-burst
// realisations are representative: per-strike peak 0.40/0.23/0.18 then 0.50/0.50/0.44,
// max 0.501 (see NOTES-cell.md: membrane noise-realisation spread is large, §7.2).
t = ba.time / ma.SR;
strike(t0) = (t >= t0) * (t < t0 + 0.02);          // 20 ms gate pulse, rising edge fires
towerChange = t >= 11.0;
gate = strike(0.8) + strike(4.3) + strike(7.8) + strike(11.3) + strike(14.8) + strike(18.3);
freq = select2(towerChange, freqA, freqB);
gain = select2(towerChange, gainA, gainB);

// ---------------- mode table: ideal clamped circular membrane ----------------
// Same Bessel-zero ratio set as cell_membrane.dsp (Abramowitz & Stegun table 9.5;
// Fletcher & Rossing ch. 3). Higher modes damp/radiate faster; brightness opens them.
r1 = 1.000;   b1 = 1.00;   d1 = 1.00;
r2 = 1.593;   b2 = 0.55;   d2 = 0.80;   k2 = 1.0;
r3 = 2.136;   b3 = 0.38;   d3 = 0.65;   k3 = 1.5;
r4 = 2.295;   b4 = 0.30;   d4 = 0.55;   k4 = 2.0;
r5 = 2.653;   b5 = 0.20;   d5 = 0.45;   k5 = 2.5;
r6 = 2.917;   b6 = 0.13;   d6 = 0.38;   k6 = 2.5;

maxF = 0.45 * ma.SR;
mf(r) = min(freq * r, maxF);

// ---------------- exciter: gate rising-edge noise burst (same as cell_membrane.dsp) ----------------
trigger = gate > gate';
burstT60 = 0.010;
burstCoef = exp(-6.9078 / (burstT60 * ma.SR));   // 6.9078 = ln(1000)
burst = trigger : + ~ *(burstCoef);
strikeCutoff = 400 + 4000 * brightness * brightness;
exc = no.noise : fi.highpass(2, 25) : fi.lowpass(2, strikeCutoff) : *(burst) : *(0.5);

// ---------------- modal bank + output ----------------
modeScale = 0.13;
modes = exc <:
    pm.modeFilter(mf(r1), max(decay * d1, 0.01), b1)
  , pm.modeFilter(mf(r2), max(decay * d2, 0.01), b2 * brightness ^ k2)
  , pm.modeFilter(mf(r3), max(decay * d3, 0.01), b3 * brightness ^ k3)
  , pm.modeFilter(mf(r4), max(decay * d4, 0.01), b4 * brightness ^ k4)
  , pm.modeFilter(mf(r5), max(decay * d5, 0.01), b5 * brightness ^ k5)
  , pm.modeFilter(mf(r6), max(decay * d6, 0.01), b6 * brightness ^ k6)
  :> *(modeScale);

process = modes : *(gain);
