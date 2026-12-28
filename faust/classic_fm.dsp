declare name "classic_fm";
declare version "0.1";
declare author "son-net spike";
declare description "INTERIM Classic BT voice (undecided between classic2_soft / classic2_reso): FM bell copied from the BLE lab ble2_fm.dsp index-high example (2-operator phase modulation, carrier + index(t)*modulator at ratio 3.5, modDecay 0.35; both phases restart on the gate rising edge; brightness = peak FM index scaled by the Carson guard; amplitude envelope T60 = decay). Adds a post output lowpass control outLP (default 1200 Hz) after the FM stage; the host maps the existing Classic LP cutoff setting onto outLP and keeps ratio/modDecay fixed (not exposed in the app). Interim status: swap this DSP + ClassicFmDsp.h if the user picks soft/reso pings later.";

import("stdfaust.lib");

// ---------------- controls (host sets these by name via UI zones) ----------------
freq       = hslider("freq[unit:Hz]", 262, 80, 1200, 0.01);     // carrier fundamental (classic ping register default)
decay      = hslider("decay[unit:s]", 0.9, 0.05, 4.0, 0.001);   // carrier amplitude T60 in seconds
brightness = hslider("brightness", 0.9, 0, 1, 0.001);           // peak FM index (lab scale: 0.9 = index-high example)
ratio      = hslider("ratio", 3.5, 0.5, 8.0, 0.01);             // modulator:carrier ratio (fixed 3.5 by host)
modDecay   = hslider("modDecay", 0.35, 0.05, 1.0, 0.001);       // index T60 as a fraction of decay (fixed 0.35 by host)
gate       = hslider("gate", 0, 0, 1, 1);                       // strike trigger (rising edge, any gate length)
gain       = hslider("gain", 0.8, 0, 1, 0.001);                 // output level (host kBaseGain classic = 0.8)
outLP      = hslider("outLP[unit:Hz]", 1200, 300, 12000, 1);    // post FM lowpass (host Classic LP cutoff setting)

// ---------------- strike envelopes (same gate-edge protocol as ble2_fm / bar) ----------------
trigger = gate > gate';
ampCoef = exp(-6.9078 / (max(decay, 0.01) * ma.SR));            // 6.9078 = ln(1000): T60 = decay
ampEnv = trigger : + ~ *(ampCoef);
modT60 = max(decay * modDecay, 0.005);
modCoef = exp(-6.9078 / (modT60 * ma.SR));
modEnv = trigger : + ~ *(modCoef);                              // fast index decay -> struck transient, clean tail

// ---------------- strike-synchronous phases ----------------
// since = samples since the last gate rising edge (0 at the trigger sample).
// Both phases restart at 0 every strike so every strike is identical and no
// phase drift accumulates between sequence hits.
counter = 1 : + ~ *(1 - trigger);
since = counter - 1;
pc = ma.frac(since * freq / ma.SR);
phm = ma.frac(since * freq * ratio / ma.SR);   // modulator phase (pm is the physmodels alias)

// ---------------- FM index with Nyquist guard ----------------
// Carson: sidebands live in (idx+1)*f_mod; keep (idx+1)*f_mod <= 0.45*SR with peak index 6.
fMod = max(freq * max(ratio, 0.5), 1.0);
maxIdx = min(6.0, max(0.0, 0.45 * ma.SR / fMod - 1.0));
idx = brightness * maxIdx * modEnv;

// ---------------- 2-operator phase modulation + post lowpass + output ----------------
fm = sin(2 * ma.PI * pc + idx * sin(2 * ma.PI * phm));
fmLevel = 0.85;  // same level trim as ble2_fm (single strike peak ~0.675 at gain 0.8, 330 Hz)
lpHz = min(outLP, 0.45 * ma.SR);
process = (fm * ampEnv * fmLevel * gain) : fi.lowpass(2, lpHz);
