declare name "classic2_reso";
declare version "0.1";
declare author "son-net spike";
declare description "Resonant Classic ping: struck free-free beam / metal modal bank (ratios 1 : 2.756 : 5.404 : 8.933 : 13.344, decayMul 1.6) with longer-ringing upper partials (T60 factors 1.00/0.95/0.90/0.85/0.80 vs classic_ping 1.00/0.85/0.70/0.55/0.45) and richer upper base gains (1.00/0.55/0.34/0.20/0.12), 2nd-order post lowpass lp default 900 Hz, 12 ms raised-cosine attack, plus a slight strike pitch droop control (droop 0..1: modes start up to 1.2 % sharp and relax to nominal, T60 0.15 s). Gain 0.6.";

import("stdfaust.lib");

// ---------------- controls (host sets these by name via UI zones) ----------------
freq       = hslider("freq[unit:Hz]", 262, 80, 1200, 0.01);     // fundamental ping pitch (196 / 262 / 330 / 392 Hz device classes)
decay      = hslider("decay[unit:s]", 0.9, 0.05, 4.0, 0.001);   // fundamental T60 before decayMul (1.6 -> 1.44 s at default)
brightness = hslider("brightness", 0.6, 0, 1, 0.001);           // upper-mode gain + strike cutoff
lp         = hslider("lp[unit:Hz]", 900, 200, 5000, 1);         // post lowpass (900 Hz default: more character than soft, still under BLE)
droop      = hslider("droop", 0.3, 0, 1, 0.01);                 // pitch droop depth (0 = none; 1 = modes start 1.2 % sharp)
gate       = hslider("gate", 0, 0, 1, 1);                       // strike trigger (rising edge, any gate length)
gain       = hslider("gain", 0.6, 0, 1, 0.001);                 // conservative velocity headroom (peak <= 0.6 in renders)

// ---------------- mode table: same free-free beam / metal ratios as classic_ping ----------------
// Uniform free-free Euler-Bernoulli beam overtones (beta_n/beta_1)^2 with beta_n L =
// 4.730, 7.853, 10.996, 14.137, 17.279 -> ratios 1 : 2.756 : 5.404 : 8.933 : 13.344.
// vs classic_ping: upper partials ring longer (d = 0.95/0.90/0.85/0.80) and are a little
// stronger (b = 0.55/0.34/0.20/0.12) so the metallic character sustains after the strike.
r1 = 1.000;   b1 = 1.00;   d1 = 1.00;
r2 = 2.756;   b2 = 0.55;   d2 = 0.95;   k2 = 1.0;
r3 = 5.404;   b3 = 0.34;   d3 = 0.90;   k3 = 1.5;
r4 = 8.933;   b4 = 0.20;   d4 = 0.85;   k4 = 2.0;
r5 = 13.344;  b5 = 0.12;   d5 = 0.80;   k5 = 2.5;

// ---------------- slight pitch droop on the strike ----------------
// droopEnv = 1 at the gate rising edge, decays exponentially (T60 0.15 s); the modes start
// droopSpan*droop (up to 1.2 %) sharp and relax to their nominal pitch while the attack rings.
trigger = gate > gate';
droopSpan = 0.012;
droopT60 = 0.15;
droopCoef = exp(-6.9078 / (droopT60 * ma.SR));   // 6.9078 = ln(1000)
droopEnv = trigger : + ~ *(droopCoef);
pitchMul = 1 + droopSpan * droop * droopEnv;

maxF = 0.45 * ma.SR;            // keep modes below Nyquist at any host sample rate
mf(r) = min(freq * r * pitchMul, maxF);

// ---------------- exciter: gate rising-edge noise burst (same as ble_bar2 / classic_ping metal) ----------------
burstT60 = 0.006;
burstCoef = exp(-6.9078 / (burstT60 * ma.SR));
burst = trigger : + ~ *(burstCoef);
strikeCutoff = 1000 + 12000 * brightness * brightness;
exc = no.noise : fi.highpass(2, 40) : fi.lowpass(2, strikeCutoff) : *(burst) : *(0.5);

// ---------------- modal bank (bar2 metal decayMul 1.6; modeScale tuned to peak ~0.45 at gain 0.6) ----------------
decayMul = 1.6;
modeScale = 0.2175;
modes = exc <:
    pm.modeFilter(mf(r1), max(decay * decayMul * d1, 0.01), b1)
  , pm.modeFilter(mf(r2), max(decay * decayMul * d2, 0.01), b2 * brightness ^ k2)
  , pm.modeFilter(mf(r3), max(decay * decayMul * d3, 0.01), b3 * brightness ^ k3)
  , pm.modeFilter(mf(r4), max(decay * decayMul * d4, 0.01), b4 * brightness ^ k4)
  , pm.modeFilter(mf(r5), max(decay * decayMul * d5, 0.01), b5 * brightness ^ k5)
  :> *(modeScale);

// ---------------- gentle attack: 12 ms raised-cosine fade-in after every strike ----------------
attN = max(1, int(0.012 * ma.SR));
counter = 1 : + ~ *(1 - trigger);
since = counter - 1;
attEnv = 0.5 * (1 - cos(ma.PI * min(since, attN) / attN));

// ---------------- post lowpass + output ----------------
lpHz = min(lp, 0.45 * ma.SR);
process = (modes * attEnv) : fi.lowpass(2, lpHz) : *(gain);
