declare name "ble_bar2";
declare version "0.2";
declare author "son-net spike";
declare description "Modal struck bar v2 for BLE events. Same gate-edge noise-burst exciter as ble_bar (v1 untouched); `material` selects marimba (1:4:10 tuned bar), vibraphone (1:4:10 tuned, mellower upper modes, longer decay) or metal/free-free beam (1:2.756:5.404:8.933:13.344). Mode frequencies clamp to 0.45*SR.";

import("stdfaust.lib");

// ---------------- controls (host sets these by name via UI zones) ----------------
freq       = hslider("freq[unit:Hz]", 330, 80, 1200, 0.01);   // fundamental (bar pitch)
decay      = hslider("decay[unit:s]", 0.9, 0.05, 4.0, 0.001); // fundamental T60 in seconds
brightness = hslider("brightness", 0.6, 0, 1, 0.001);         // high-mode gain + strike cutoff
gate       = hslider("gate", 0, 0, 1, 1);                     // strike trigger (rising edge, any gate length)
gain       = hslider("gain", 0.8, 0, 1, 0.001);               // output level
material   = hslider("material", 0, 0, 2, 1);                 // 0 marimba, 1 vibraphone, 2 metal/free bar

// ---------------- material tables ----------------
// select2 packs: pick3(marimba, vibraphone, metal)
pick3(mar, vib, met) = select2(material < 0.5, select2(material < 1.5, met, vib), mar);

// mode 1 is always the fundamental (ratio 1, base gain 1, T60 factor 1, brightness exp 0).
// Mode ratios:
//  - marimba:   tuned bar 1 : 3.99 : 10.15 : 18.20 : 29.60 (overtone bars tuned to 2 and 3
//               octaves above the fundamental, as in ble_bar v1).
//  - vibraphone: same 1 : 4 : 10 tuned-bar family, mellower upper modes and a longer
//               decay multiplier (2x) - a softer, ringing metal bar.
//  - metal/free bar: uniform free-free Euler-Bernoulli beam ratios (beta_n/beta_1)^2 with
//               beta_n L = 4.730, 7.853, 10.996, 14.137, 17.279 -> 1 : 2.756 : 5.404 :
//               8.933 : 13.344 (standard free-free beam overtones, Fletcher & Rossing).
r2 = pick3(3.99,  4.00,  2.756);
r3 = pick3(10.15, 10.00, 5.404);
r4 = pick3(18.20, 18.20, 8.933);
r5 = pick3(29.60, 29.60, 13.344);

bg2 = pick3(0.42, 0.30, 0.50);
bg3 = pick3(0.20, 0.12, 0.30);
bg4 = pick3(0.09, 0.05, 0.18);
bg5 = pick3(0.04, 0.02, 0.10);

df2 = pick3(0.65, 0.85, 0.85);
df3 = pick3(0.42, 0.65, 0.70);
df4 = pick3(0.28, 0.50, 0.55);
df5 = pick3(0.18, 0.40, 0.45);

decayMul = pick3(1.0, 2.0, 1.6);
cutBase  = pick3(600, 400, 1000);       // strike noise lowpass start
cutSpan  = pick3(9000, 5000, 12000);    // extra cutoff at brightness = 1

// Nyquist clamp: all mode frequencies stay at or below 0.45*SR. At freq = 1200 Hz the
// marimba/vibraphone top modes (1200*29.6 = 35520) and 4th mode (1200*18.2 = 21840) would
// exceed 0.45*SR (19845 at 44.1 kHz), so they are folded down onto the clamp.
maxF = 0.45 * ma.SR;
mf(r) = min(freq * r, maxF);

// ---------------- exciter (identical to ble_bar v1) ----------------
// Rising edge of gate -> 1-sample trigger -> decaying burst envelope (T60 = 6 ms),
// white noise HP 40 Hz -> LP cutoff 600 + 9000*brightness^2 (material-adjusted) -> *0.5.
trigger = gate > gate';
burstT60 = 0.006;
burstCoef = exp(-6.9078 / (burstT60 * ma.SR));
burst = trigger : + ~ *(burstCoef);
strikeCutoff = cutBase + cutSpan * brightness * brightness;
exc = no.noise : fi.highpass(2, 40) : fi.lowpass(2, strikeCutoff) : *(burst) : *(0.5);

// ---------------- modal bank + output ----------------
// Brightness exponents shared across materials: 0, 1.0, 1.5, 2.0, 2.5.
// Per-material output scale: marimba matches ble_bar v1 (0.40); vibraphone upper modes
// are mellower so 0.42; metal/free-bar has hotter low upper modes (2nd at 2.76x) so 0.32.
modeScale = pick3(0.40, 0.42, 0.32);
modes = exc <:
    pm.modeFilter(mf(1.0), max(decay * decayMul, 0.01), 1.0)
  , pm.modeFilter(mf(r2), max(decay * decayMul * df2, 0.01), bg2 * brightness ^ 1.0)
  , pm.modeFilter(mf(r3), max(decay * decayMul * df3, 0.01), bg3 * brightness ^ 1.5)
  , pm.modeFilter(mf(r4), max(decay * decayMul * df4, 0.01), bg4 * brightness ^ 2.0)
  , pm.modeFilter(mf(r5), max(decay * decayMul * df5, 0.01), bg5 * brightness ^ 2.5)
  :> *(modeScale);

process = modes : *(gain);
