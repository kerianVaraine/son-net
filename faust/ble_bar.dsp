declare name "ble_bar";
declare version "0.1";
declare author "son-net spike";
declare description "Modal struck bar for BLE events. Five marimba-tuned modes (pm.modeFilter) excited by a short band-limited noise burst fired on the rising edge of gate.";

import("stdfaust.lib");

// ---------------- controls (host sets these by name via UI zones) ----------------
freq       = hslider("freq[unit:Hz]", 330, 80, 1200, 0.01);   // fundamental (bar pitch)
decay      = hslider("decay[unit:s]", 0.9, 0.05, 4.0, 0.001); // fundamental T60 in seconds
brightness = hslider("brightness", 0.6, 0, 1, 0.001);         // high-mode gain + strike cutoff
gate       = hslider("gate", 0, 0, 1, 1);                     // strike trigger (rising edge, any gate length)
gain       = hslider("gain", 0.8, 0, 1, 0.001);               // output level

// ---------------- mode table ----------------
// Tuned marimba bar overtones: fundamental 1 : 2nd ~4 : 3rd ~10 (overtones tuned
// to 2 and 3 octaves above f0, the classic marimba tuning; a uniform free-free
// beam would give 1 : 2.756 : 5.40 : 8.93 : 13.34 ..., which rings glassy/bell-like
// instead of wooden). Higher partials radiate/damp faster, so T60 shrinks per mode.
// Brightness opens the upper modes progressively: m_i gain = base * brightness^k.
r1 = 1.00;   b1 = 1.00;   d1 = 1.00;
r2 = 3.99;   b2 = 0.42;   d2 = 0.65;   k2 = 1.0;
r3 = 10.15;  b3 = 0.20;   d3 = 0.42;   k3 = 1.5;
r4 = 18.20;  b4 = 0.09;   d4 = 0.28;   k4 = 2.0;
r5 = 29.60;  b5 = 0.04;   d5 = 0.18;   k5 = 2.5;

maxF = 0.42 * ma.SR;   // keep modes below Nyquist at any host sample rate
mf(r) = min(freq * r, maxF);

// ---------------- exciter ----------------
// Rising edge of gate -> 1-sample trigger -> exponentially decaying burst envelope
// (T60 = 6 ms). The noise is band-limited: HP 40 Hz removes DC, LP cutoff rises with
// brightness (strike position / hardness on the bar).
trigger = gate > gate';
burstT60 = 0.006;
burstCoef = exp(-6.9078 / (burstT60 * ma.SR));   // 6.9078 = ln(1000)
burst = trigger : + ~ *(burstCoef);
strikeCutoff = 600 + 9000 * brightness * brightness;
exc = no.noise : fi.highpass(2, 40) : fi.lowpass(2, strikeCutoff) : *(burst) : *(0.5);

// ---------------- modal bank + output ----------------
// modeScale sets nominal peak near full scale at default settings (measured in harness).
modeScale = 0.40;
modes = exc <:
    pm.modeFilter(mf(r1), max(decay * d1, 0.01), b1)
  , pm.modeFilter(mf(r2), max(decay * d2, 0.01), b2 * brightness ^ k2)
  , pm.modeFilter(mf(r3), max(decay * d3, 0.01), b3 * brightness ^ k3)
  , pm.modeFilter(mf(r4), max(decay * d4, 0.01), b4 * brightness ^ k4)
  , pm.modeFilter(mf(r5), max(decay * d5, 0.01), b5 * brightness ^ k5)
  :> *(modeScale);

process = modes : *(gain);
