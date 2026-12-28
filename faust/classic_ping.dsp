declare name "classic_ping";
declare version "0.3";
declare author "son-net spike";
declare description "Soft sparse ping candidate to replace the harsh square Classic sound. Metal free-free beam modal bank (ratios 1 : 2.756 : 5.404 : 8.933 : 13.344, same table as ble_bar2 material 2) excited by a short noise burst on the rising edge of gate, with a 12 ms raised-cosine output attack and a 2nd-order post lowpass control (lp, default 600 Hz).";

import("stdfaust.lib");

// ---------------- controls (host sets these by name via UI zones) ----------------
freq       = hslider("freq[unit:Hz]", 262, 80, 1200, 0.01);     // fundamental ping pitch (196 / 262 / 330 Hz device classes)
decay      = hslider("decay[unit:s]", 0.9, 0.05, 4.0, 0.001);   // fundamental T60 in seconds
brightness = hslider("brightness", 0.6, 0, 1, 0.001);           // high-mode gain + strike cutoff
lp         = hslider("lp[unit:Hz]", 600, 200, 5000, 1);         // post lowpass (~600 Hz default = soft)
gate       = hslider("gate", 0, 0, 1, 1);                       // strike trigger (rising edge, any gate length)
gain       = hslider("gain", 0.6, 0, 1, 0.001);                 // conservative velocity headroom (peak <= 0.6 in renders)

// ---------------- mode table: same free-free beam / metal as ble_bar2 material 2 ----------------
// Uniform free-free Euler-Bernoulli beam overtones (beta_n/beta_1)^2 with beta_n L =
// 4.730, 7.853, 10.996, 14.137, 17.279 -> ratios 1 : 2.756 : 5.404 : 8.933 : 13.344
// (identical ratios, base gains, T60 factors, brightness exponents and decayMul as
// ble_bar2 metal, see NOTES.md §7.3).
r1 = 1.000;   b1 = 1.00;  d1 = 1.00;
r2 = 2.756;   b2 = 0.50;  d2 = 0.85;  k2 = 1.0;
r3 = 5.404;   b3 = 0.30;  d3 = 0.70;  k3 = 1.5;
r4 = 8.933;   b4 = 0.18;  d4 = 0.55;  k4 = 2.0;
r5 = 13.344;  b5 = 0.10;  d5 = 0.45;  k5 = 2.5;

maxF = 0.45 * ma.SR;            // keep modes below Nyquist at any host sample rate
mf(r) = min(freq * r, maxF);

// ---------------- exciter: gate rising-edge noise burst (as ble_bar / ble_bar2 metal) ----------------
trigger = gate > gate';
burstT60 = 0.006;
burstCoef = exp(-6.9078 / (burstT60 * ma.SR));   // 6.9078 = ln(1000)
burst = trigger : + ~ *(burstCoef);
strikeCutoff = 1000 + 12000 * brightness * brightness;   // bar2 metal strike cutoff
exc = no.noise : fi.highpass(2, 40) : fi.lowpass(2, strikeCutoff) : *(burst) : *(0.5);

// ---------------- modal bank (bar2 metal: decayMul 1.6, modeScale 0.32) ----------------
decayMul = 1.6;
modeScale = 0.32;
modes = exc <:
    pm.modeFilter(mf(r1), max(decay * decayMul * d1, 0.01), b1)
  , pm.modeFilter(mf(r2), max(decay * decayMul * d2, 0.01), b2 * brightness ^ k2)
  , pm.modeFilter(mf(r3), max(decay * decayMul * d3, 0.01), b3 * brightness ^ k3)
  , pm.modeFilter(mf(r4), max(decay * decayMul * d4, 0.01), b4 * brightness ^ k4)
  , pm.modeFilter(mf(r5), max(decay * decayMul * d5, 0.01), b5 * brightness ^ k5)
  :> *(modeScale);

// ---------------- gentle attack: 12 ms raised-cosine fade-in after every strike ----------------
// counter = samples since the last gate rising edge (1 at the trigger sample); since = counter - 1.
// attEnv rises 0 -> 1 over attN samples (0.5*(1-cos(pi*x))), stays 1 afterwards.
attN = max(1, int(0.012 * ma.SR));
counter = 1 : + ~ *(1 - trigger);
since = counter - 1;
attEnv = 0.5 * (1 - cos(ma.PI * min(since, attN) / attN));

// ---------------- post lowpass + output ----------------
lpHz = min(lp, 0.45 * ma.SR);
process = (modes * attEnv) : fi.lowpass(2, lpHz) : *(gain);
