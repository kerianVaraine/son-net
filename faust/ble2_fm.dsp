declare name "ble2_fm";
declare version "0.1";
declare author "son-net spike";
declare description "FM bell/marimba alternative instrument for BLE. Two-operator phase modulation: carrier sin(2*pi*f*t + idx(t)*sin(2*pi*f*ratio*t)), both phases restart on the gate rising edge. Amplitude envelope T60 = decay; modulator index envelope T60 = decay*modDecay decays faster than the amplitude (strike brightness transient -> clean sine tail). brightness = peak FM index (0 = pure sine), ratio = modulator/carrier (3.5 = inharmonic bell, 4 = marimba-ish), index capped so Carson sidebands stay below Nyquist.";

import("stdfaust.lib");

// ---------------- controls (host sets these by name via UI zones) ----------------
freq       = hslider("freq[unit:Hz]", 330, 80, 1200, 0.01);    // carrier fundamental
decay      = hslider("decay[unit:s]", 0.9, 0.05, 4.0, 0.001);  // carrier amplitude T60 in seconds
brightness = hslider("brightness", 0.6, 0, 1, 0.001);          // peak FM index (0 = pure sine, 1 = brightest)
ratio      = hslider("ratio", 3.5, 0.5, 8.0, 0.01);            // modulator:carrier frequency ratio
modDecay   = hslider("modDecay", 0.35, 0.05, 1.0, 0.001);      // modulator index T60 as a fraction of decay
gate       = hslider("gate", 0, 0, 1, 1);                      // strike trigger (rising edge, any gate length)
gain       = hslider("gain", 0.8, 0, 1, 0.001);                // output level

// ---------------- strike envelopes (same gate-edge protocol as the bar) ----------------
trigger = gate > gate';
ampCoef = exp(-6.9078 / (max(decay, 0.01) * ma.SR));
ampEnv = trigger : + ~ *(ampCoef);
modT60 = max(decay * modDecay, 0.005);
modCoef = exp(-6.9078 / (modT60 * ma.SR));
modEnv = trigger : + ~ *(modCoef);

// ---------------- strike-synchronous phases ----------------
// since = samples since the last gate rising edge (0 at the trigger sample), as in
// classic_ping.dsp. Both phases restart at 0 every strike so every strike is identical
// regardless of what the oscillators were doing before the trigger.
counter = 1 : + ~ *(1 - trigger);
since = counter - 1;
pc = ma.frac(since * freq / ma.SR);
phm = ma.frac(since * freq * ratio / ma.SR);   // modulator phase (pm is the physmodels alias)

// ---------------- FM index with Nyquist guard ----------------
// Carson: sidebands live in (idx+1)*f_mod; keep (idx+1)*f_mod <= 0.45*SR with peak index 6.
fMod = max(freq * max(ratio, 0.5), 1.0);
maxIdx = min(6.0, max(0.0, 0.45 * ma.SR / fMod - 1.0));
idx = brightness * maxIdx * modEnv;

// ---------------- 2-operator phase modulation + output ----------------
fm = sin(2 * ma.PI * pc + idx * sin(2 * ma.PI * phm));
fmLevel = 0.85;  // tuned so the default strike (gain 0.8, brightness 0.6) peaks at ~0.675 like bar2 marimba 330 Hz
process = fm * ampEnv * fmLevel * gain;
