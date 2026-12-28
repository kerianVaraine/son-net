declare name "classic2_soft";
declare version "0.1";
declare author "son-net spike";
declare description "Maximally unobtrusive Classic ping: struck membrane bank (Bessel-zero ratios 1 : 1.593 : 2.136 : 2.295 : 2.653 : 2.917) in a sine-mode, fundamental-dominant weighting (upper-mode base gains 0.32/0.18/0.12/0.08/0.05), soft 10 ms noise-burst mallet strike, 25 ms raised-cosine output attack, 2nd-order post lowpass (lp default 500 Hz) and conservative gain 0.6. Decay control is the fundamental T60 directly.";

import("stdfaust.lib");

// ---------------- controls (host sets these by name via UI zones) ----------------
freq       = hslider("freq[unit:Hz]", 262, 80, 1200, 0.01);     // fundamental ping pitch (196 / 262 / 330 / 392 Hz device classes)
decay      = hslider("decay[unit:s]", 0.9, 0.05, 4.0, 0.001);   // fundamental T60 in seconds
brightness = hslider("brightness", 0.6, 0, 1, 0.001);           // upper-mode gain + strike cutoff
lp         = hslider("lp[unit:Hz]", 500, 200, 5000, 1);         // post lowpass (500 Hz default = maximally soft)
gate       = hslider("gate", 0, 0, 1, 1);                       // strike trigger (rising edge, any gate length)
gain       = hslider("gain", 0.6, 0, 1, 0.001);                 // conservative velocity headroom (peak <= 0.6 in renders)

// ---------------- mode table: clamped circular membrane (cell_membrane) ----------------
// Mode ratios are Bessel-zero ratios j_{m,n}/j_{0,1}: 1, 1.593, 2.136, 2.295, 2.653, 2.917.
// Same T60 factors as cell_membrane (higher modes damp faster), but the base gains are
// pulled strongly toward the fundamental ("sine-mode"): with lp at 500 Hz the result is a
// near-sinusoidal ping rather than a drum thud.
r1 = 1.000;   b1 = 1.00;   d1 = 1.00;
r2 = 1.593;   b2 = 0.32;   d2 = 0.80;   k2 = 1.0;
r3 = 2.136;   b3 = 0.18;   d3 = 0.65;   k3 = 1.5;
r4 = 2.295;   b4 = 0.12;   d4 = 0.55;   k4 = 2.0;
r5 = 2.653;   b5 = 0.08;   d5 = 0.45;   k5 = 2.5;
r6 = 2.917;   b6 = 0.05;   d6 = 0.38;   k6 = 2.5;

maxF = 0.45 * ma.SR;            // keep modes below Nyquist at any host sample rate
mf(r) = min(freq * r, maxF);

// ---------------- exciter: soft membrane mallet burst (10 ms, as cell_membrane) ----------------
trigger = gate > gate';
burstT60 = 0.010;
burstCoef = exp(-6.9078 / (burstT60 * ma.SR));   // 6.9078 = ln(1000)
burst = trigger : + ~ *(burstCoef);
strikeCutoff = 400 + 4000 * brightness * brightness;
exc = no.noise : fi.highpass(2, 25) : fi.lowpass(2, strikeCutoff) : *(burst) : *(0.5);

// ---------------- modal bank: decay is the fundamental T60 directly (no decayMul) ----------------
modeScale = 0.196;  // tuned so the loudest device-class strike peaks near 0.45 at gain 0.6 (demo pattern)
modes = exc <:
    pm.modeFilter(mf(r1), max(decay * d1, 0.01), b1)
  , pm.modeFilter(mf(r2), max(decay * d2, 0.01), b2 * brightness ^ k2)
  , pm.modeFilter(mf(r3), max(decay * d3, 0.01), b3 * brightness ^ k3)
  , pm.modeFilter(mf(r4), max(decay * d4, 0.01), b4 * brightness ^ k4)
  , pm.modeFilter(mf(r5), max(decay * d5, 0.01), b5 * brightness ^ k5)
  , pm.modeFilter(mf(r6), max(decay * d6, 0.01), b6 * brightness ^ k6)
  :> *(modeScale);

// ---------------- gentle attack: 25 ms raised-cosine fade-in after every strike ----------------
// counter = samples since the last gate rising edge (1 at the trigger sample); since = counter - 1.
// attEnv rises 0 -> 1 over attN samples (0.5*(1-cos(pi*x))), stays 1 afterwards.
attN = max(1, int(0.025 * ma.SR));
counter = 1 : + ~ *(1 - trigger);
since = counter - 1;
attEnv = 0.5 * (1 - cos(ma.PI * min(since, attN) / attN));

// ---------------- post lowpass + output ----------------
lpHz = min(lp, 0.45 * ma.SR);
process = (modes * attEnv) : fi.lowpass(2, lpHz) : *(gain);
