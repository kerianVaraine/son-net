declare name "ble2_pitchdrop";
declare version "0.1";
declare author "son-net spike";
declare description "BLE bar variant: ble_bar2 modal bank (marimba / vibraphone / metal, same tables and gate-edge noise-burst exciter) plus a strike pitch envelope. Every gate rising edge restarts the modes `pitchDrop` semitones sharp (bend = 2^(pitchDrop*env/12), env T60 = 80 ms) and the pitch settles to `freq`. At pitchDrop = 0 the output is sample-identical to ble_bar2.";

import("stdfaust.lib");

// ---------------- controls (host sets these by name via UI zones) ----------------
freq       = hslider("freq[unit:Hz]", 330, 80, 1200, 0.01);   // fundamental (settled bar pitch)
decay      = hslider("decay[unit:s]", 0.9, 0.05, 4.0, 0.001); // fundamental T60 in seconds
brightness = hslider("brightness", 0.6, 0, 1, 0.001);         // high-mode gain + strike cutoff
pitchDrop  = hslider("pitchDrop[unit:st]", 4, 0, 12, 0.01);   // start offset in semitones (0 = off, = ble_bar2)
gate       = hslider("gate", 0, 0, 1, 1);                     // strike trigger (rising edge, any gate length)
gain       = hslider("gain", 0.8, 0, 1, 0.001);               // output level
material   = hslider("material", 0, 0, 2, 1);                 // 0 marimba, 1 vibraphone, 2 metal/free bar

// ---------------- material tables (identical to ble_bar2) ----------------
pick3(mar, vib, met) = select2(material < 0.5, select2(material < 1.5, met, vib), mar);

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

// ---------------- exciter + strike trigger (identical to ble_bar v1 / ble_bar2) ----------------
trigger = gate > gate';
burstT60 = 0.006;
burstCoef = exp(-6.9078 / (burstT60 * ma.SR));
burst = trigger : + ~ *(burstCoef);
strikeCutoff = cutBase + cutSpan * brightness * brightness;
exc = no.noise : fi.highpass(2, 40) : fi.lowpass(2, strikeCutoff) : *(burst) : *(0.5);

// ---------------- pitch-drop envelope (new) ----------------
// 1 at the trigger sample, decays with T60 = 80 ms (ln(1000) -> 0.1 % = settled at 80 ms):
// at 20 ms ~ 0.18, at 40 ms ~ 0.03, at 60 ms ~ 0.006 of the initial offset. The same bend
// multiplies every mode ratio, so the bar keeps its harmonic structure while it glides
// down into pitch (chiptune/blip "peow"); the pitch is settled well before the ring-out.
dropT60 = 0.08;
dropCoef = exp(-6.9078 / (dropT60 * ma.SR));
dropEnv = trigger : + ~ *(dropCoef);
bend = 2.0 ^ (pitchDrop * dropEnv / 12.0);

// Nyquist clamp: all mode frequencies stay at or below 0.45*SR (also while bent up).
maxF = 0.45 * ma.SR;
mf(r) = min(freq * bend * r, maxF);

// ---------------- modal bank + output (as ble_bar2) ----------------
modeScale = pick3(0.40, 0.42, 0.32);
modes = exc <:
    pm.modeFilter(mf(1.0), max(decay * decayMul, 0.01), 1.0)
  , pm.modeFilter(mf(r2), max(decay * decayMul * df2, 0.01), bg2 * brightness ^ 1.0)
  , pm.modeFilter(mf(r3), max(decay * decayMul * df3, 0.01), bg3 * brightness ^ 1.5)
  , pm.modeFilter(mf(r4), max(decay * decayMul * df4, 0.01), bg4 * brightness ^ 2.0)
  , pm.modeFilter(mf(r5), max(decay * decayMul * df5, 0.01), bg5 * brightness ^ 2.5)
  :> *(modeScale);

process = modes : *(gain);
