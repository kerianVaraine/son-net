declare name "wifi_additive";
declare version "0.2";
declare author "son-net";
declare description "WiFi additive spectral chord for the Faust engine: 16 smoothed sine partials with golden-ratio phase spread (os.oscp), per-partial freq/gain smoothed by one-pole si.smooth with tau=smooth seconds, equal-power auto-normalization norm = min(headroom*levelTrim / sqrt(sum(g_i^2)+eps), maxAutoNorm) * manual norm override, 2nd-order post lowpass (brightness, default 12 kHz ~ off) and gain. Mono out. Partial amplitudes/freqs come from Mapper.partialTargets unchanged.";

import("stdfaust.lib");

// ---------------- tunable constants ----------------
// Effective headroom H = headroom * levelTrim. With headroom 0.5 -> H = 0.125 = 0.5 * 0.25, where
// 0.5 is the SoLoud sine waveform amplitude and 0.25 the mapper gain trim: for equal-raw
// mapper targets the equal-power RMS then matches the SoLoud partial pool exactly.
levelTrim = 0.25;
maxAutoNorm = 4.0;          // clamp: a single faint partial never explodes
eps = 1e-8;

// ---------------- global controls ----------------
smooth     = hslider("smooth[unit:s]", 3.0, 0.01, 10.0, 0.001);   // one-pole time constant (tau) for partial freq/gain glides
brightness = hslider("brightness[unit:Hz]", 12000, 100, 20000, 1);  // post lowpass cutoff (12 kHz = effectively off)
headroom   = hslider("headroom", 0.5, 0.1, 1.0, 0.001);          // equal-power peak budget (effective H = headroom*levelTrim)
norm       = hslider("norm", 1.0, 0, 2, 0.001);                   // manual multiplier on top of auto equal-power norm (default 1)
gain       = hslider("gain", 1.0, 0, 1, 0.001);                   // output level

// ---------------- 16 partial controls (init 0) ----------------
p1f = hslider("p1f[unit:Hz]", 0, 0, 4000, 0.01);
p1g = hslider("p1g", 0, 0, 1, 0.001);
p2f = hslider("p2f[unit:Hz]", 0, 0, 4000, 0.01);
p2g = hslider("p2g", 0, 0, 1, 0.001);
p3f = hslider("p3f[unit:Hz]", 0, 0, 4000, 0.01);
p3g = hslider("p3g", 0, 0, 1, 0.001);
p4f = hslider("p4f[unit:Hz]", 0, 0, 4000, 0.01);
p4g = hslider("p4g", 0, 0, 1, 0.001);
p5f = hslider("p5f[unit:Hz]", 0, 0, 4000, 0.01);
p5g = hslider("p5g", 0, 0, 1, 0.001);
p6f = hslider("p6f[unit:Hz]", 0, 0, 4000, 0.01);
p6g = hslider("p6g", 0, 0, 1, 0.001);
p7f = hslider("p7f[unit:Hz]", 0, 0, 4000, 0.01);
p7g = hslider("p7g", 0, 0, 1, 0.001);
p8f = hslider("p8f[unit:Hz]", 0, 0, 4000, 0.01);
p8g = hslider("p8g", 0, 0, 1, 0.001);
p9f = hslider("p9f[unit:Hz]", 0, 0, 4000, 0.01);
p9g = hslider("p9g", 0, 0, 1, 0.001);
p10f = hslider("p10f[unit:Hz]", 0, 0, 4000, 0.01);
p10g = hslider("p10g", 0, 0, 1, 0.001);
p11f = hslider("p11f[unit:Hz]", 0, 0, 4000, 0.01);
p11g = hslider("p11g", 0, 0, 1, 0.001);
p12f = hslider("p12f[unit:Hz]", 0, 0, 4000, 0.01);
p12g = hslider("p12g", 0, 0, 1, 0.001);
p13f = hslider("p13f[unit:Hz]", 0, 0, 4000, 0.01);
p13g = hslider("p13g", 0, 0, 1, 0.001);
p14f = hslider("p14f[unit:Hz]", 0, 0, 4000, 0.01);
p14g = hslider("p14g", 0, 0, 1, 0.001);
p15f = hslider("p15f[unit:Hz]", 0, 0, 4000, 0.01);
p15g = hslider("p15g", 0, 0, 1, 0.001);
p16f = hslider("p16f[unit:Hz]", 0, 0, 4000, 0.01);
p16g = hslider("p16g", 0, 0, 1, 0.001);

sm = ba.tau2pole(max(smooth, 0.001));

p1fs = p1f : si.smooth(sm);
p1gs = p1g : si.smooth(sm);
p2fs = p2f : si.smooth(sm);
p2gs = p2g : si.smooth(sm);
p3fs = p3f : si.smooth(sm);
p3gs = p3g : si.smooth(sm);
p4fs = p4f : si.smooth(sm);
p4gs = p4g : si.smooth(sm);
p5fs = p5f : si.smooth(sm);
p5gs = p5g : si.smooth(sm);
p6fs = p6f : si.smooth(sm);
p6gs = p6g : si.smooth(sm);
p7fs = p7f : si.smooth(sm);
p7gs = p7g : si.smooth(sm);
p8fs = p8f : si.smooth(sm);
p8gs = p8g : si.smooth(sm);
p9fs = p9f : si.smooth(sm);
p9gs = p9g : si.smooth(sm);
p10fs = p10f : si.smooth(sm);
p10gs = p10g : si.smooth(sm);
p11fs = p11f : si.smooth(sm);
p11gs = p11g : si.smooth(sm);
p12fs = p12f : si.smooth(sm);
p12gs = p12g : si.smooth(sm);
p13fs = p13f : si.smooth(sm);
p13gs = p13g : si.smooth(sm);
p14fs = p14f : si.smooth(sm);
p14gs = p14g : si.smooth(sm);
p15fs = p15f : si.smooth(sm);
p15gs = p15g : si.smooth(sm);
p16fs = p16f : si.smooth(sm);
p16gs = p16g : si.smooth(sm);

// Deterministic pseudo-random initial phase per partial (golden-ratio spread):
//   phi_i = 2*PI * frac(i*i * 0.6180339887498949), i = 1..16 (radians; quadratic
// golden-ratio spread: nonlinear in slot index, so same-MHz harmonic stacks x1,x2,x3...
// are NOT time-shifted copies of each other -> lower crest factor).
partials = os.oscp(p1fs, 0) * p1gs + os.oscp(p2fs, 0) * p2gs + os.oscp(p3fs, 0) * p3gs + os.oscp(p4fs, 0) * p4gs + os.oscp(p5fs, 0) * p5gs + os.oscp(p6fs, 0) * p6gs + os.oscp(p7fs, 0) * p7gs + os.oscp(p8fs, 0) * p8gs + os.oscp(p9fs, 0) * p9gs + os.oscp(p10fs, 0) * p10gs + os.oscp(p11fs, 0) * p11gs + os.oscp(p12fs, 0) * p12gs + os.oscp(p13fs, 0) * p13gs + os.oscp(p14fs, 0) * p14gs + os.oscp(p15fs, 0) * p15gs + os.oscp(p16fs, 0) * p16gs;

// Gain power sum from the actual smoothed gains; equal-power norm keeps RMS constant.
sumSq = p1gs * p1gs + p2gs * p2gs + p3gs * p3gs + p4gs * p4gs + p5gs * p5gs + p6gs * p6gs + p7gs * p7gs + p8gs * p8gs + p9gs * p9gs + p10gs * p10gs + p11gs * p11gs + p12gs * p12gs + p13gs * p13gs + p14gs * p14gs + p15gs * p15gs + p16gs * p16gs;
autoNorm = min(headroom * levelTrim / sqrt(sumSq + eps), maxAutoNorm);
scale = autoNorm * norm;

// Post lowpass clamped below Nyquist, then output gain. No in-DSP softclip: at default
// headroom the analytic worst-case coherent peak is H * sqrt(16) = 0.5 for any gains
// <= 1; phase spread lowers real crest further, and the native mix clamps at +/-0.95.
lpHz = min(brightness, 0.45 * ma.SR);
process = ((partials * scale) : fi.lowpass(2, lpHz)) : *(gain);
