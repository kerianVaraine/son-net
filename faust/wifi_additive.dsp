declare name "wifi_additive";
declare version "0.3";
declare author "son-net";
declare description "WiFi additive spectral chord for the Faust engine: 32 smoothed sine partials with quadratic golden-ratio phase spread (os.oscp), per-partial freq/gain smoothed by one-pole si.smooth with tau=smooth seconds, equal-power auto-normalization norm = min(headroom*levelTrim / sqrt(sum(g_i^2)+eps), maxAutoNorm) * manual norm override, 2nd-order post lowpass (brightness, default 12 kHz ~ off) and gain. Mono out. Partial amplitudes/freqs come from Mapper.partialTargets unchanged.";

import("stdfaust.lib");

// ---------------- tunable constants ----------------
// Effective headroom H = headroom * levelTrim. With headroom 0.5 -> H = 0.125 = 0.5 * 0.25, where
// 0.5 is the legacy sine waveform amplitude and 0.25 the mapper gain trim: for equal-raw
// mapper targets the equal-power RMS matches the legacy partial pool exactly.
levelTrim = 0.25;
maxAutoNorm = 4.0;          // clamp: a single faint partial never explodes
eps = 1e-8;

// ---------------- global controls ----------------
smooth     = hslider("smooth[unit:s]", 3.0, 0.01, 10.0, 0.001);   // one-pole time constant (tau) for partial freq/gain glides
brightness = hslider("brightness[unit:Hz]", 12000, 100, 20000, 1);  // post lowpass cutoff (12 kHz = effectively off)
headroom   = hslider("headroom", 0.5, 0.1, 1.0, 0.001);          // equal-power peak budget (effective H = headroom*levelTrim)
norm       = hslider("norm", 1.0, 0, 2, 0.001);                   // manual multiplier on top of auto equal-power norm (default 1)
gain       = hslider("gain", 1.0, 0, 1, 0.001);                   // output level

// ---------------- 32 partial controls (init 0) ----------------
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
p17f = hslider("p17f[unit:Hz]", 0, 0, 4000, 0.01);
p17g = hslider("p17g", 0, 0, 1, 0.001);
p18f = hslider("p18f[unit:Hz]", 0, 0, 4000, 0.01);
p18g = hslider("p18g", 0, 0, 1, 0.001);
p19f = hslider("p19f[unit:Hz]", 0, 0, 4000, 0.01);
p19g = hslider("p19g", 0, 0, 1, 0.001);
p20f = hslider("p20f[unit:Hz]", 0, 0, 4000, 0.01);
p20g = hslider("p20g", 0, 0, 1, 0.001);
p21f = hslider("p21f[unit:Hz]", 0, 0, 4000, 0.01);
p21g = hslider("p21g", 0, 0, 1, 0.001);
p22f = hslider("p22f[unit:Hz]", 0, 0, 4000, 0.01);
p22g = hslider("p22g", 0, 0, 1, 0.001);
p23f = hslider("p23f[unit:Hz]", 0, 0, 4000, 0.01);
p23g = hslider("p23g", 0, 0, 1, 0.001);
p24f = hslider("p24f[unit:Hz]", 0, 0, 4000, 0.01);
p24g = hslider("p24g", 0, 0, 1, 0.001);
p25f = hslider("p25f[unit:Hz]", 0, 0, 4000, 0.01);
p25g = hslider("p25g", 0, 0, 1, 0.001);
p26f = hslider("p26f[unit:Hz]", 0, 0, 4000, 0.01);
p26g = hslider("p26g", 0, 0, 1, 0.001);
p27f = hslider("p27f[unit:Hz]", 0, 0, 4000, 0.01);
p27g = hslider("p27g", 0, 0, 1, 0.001);
p28f = hslider("p28f[unit:Hz]", 0, 0, 4000, 0.01);
p28g = hslider("p28g", 0, 0, 1, 0.001);
p29f = hslider("p29f[unit:Hz]", 0, 0, 4000, 0.01);
p29g = hslider("p29g", 0, 0, 1, 0.001);
p30f = hslider("p30f[unit:Hz]", 0, 0, 4000, 0.01);
p30g = hslider("p30g", 0, 0, 1, 0.001);
p31f = hslider("p31f[unit:Hz]", 0, 0, 4000, 0.01);
p31g = hslider("p31g", 0, 0, 1, 0.001);
p32f = hslider("p32f[unit:Hz]", 0, 0, 4000, 0.01);
p32g = hslider("p32g", 0, 0, 1, 0.001);

sm = ba.tau2pole(max(smooth, 0.001));

// Per-partial smoothed frequency and gain (unity-DC one-pole).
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
p17fs = p17f : si.smooth(sm);
p17gs = p17g : si.smooth(sm);
p18fs = p18f : si.smooth(sm);
p18gs = p18g : si.smooth(sm);
p19fs = p19f : si.smooth(sm);
p19gs = p19g : si.smooth(sm);
p20fs = p20f : si.smooth(sm);
p20gs = p20g : si.smooth(sm);
p21fs = p21f : si.smooth(sm);
p21gs = p21g : si.smooth(sm);
p22fs = p22f : si.smooth(sm);
p22gs = p22g : si.smooth(sm);
p23fs = p23f : si.smooth(sm);
p23gs = p23g : si.smooth(sm);
p24fs = p24f : si.smooth(sm);
p24gs = p24g : si.smooth(sm);
p25fs = p25f : si.smooth(sm);
p25gs = p25g : si.smooth(sm);
p26fs = p26f : si.smooth(sm);
p26gs = p26g : si.smooth(sm);
p27fs = p27f : si.smooth(sm);
p27gs = p27g : si.smooth(sm);
p28fs = p28f : si.smooth(sm);
p28gs = p28g : si.smooth(sm);
p29fs = p29f : si.smooth(sm);
p29gs = p29g : si.smooth(sm);
p30fs = p30f : si.smooth(sm);
p30gs = p30g : si.smooth(sm);
p31fs = p31f : si.smooth(sm);
p31gs = p31g : si.smooth(sm);
p32fs = p32f : si.smooth(sm);
p32gs = p32g : si.smooth(sm);

// Deterministic pseudo-random initial phase per partial (quadratic golden-ratio spread):
//   phi_i = 2*PI * frac(i*i * 0.6180339887498949), i = 1..32 (radians).
// Nonlinear in slot index, so same-MHz harmonic stacks (x1,x2,x3...) and wrapped duplicates
// in different slots are NOT time-shifted copies of each other -> lower crest factor.
partials = os.oscp(p1fs, 3.883222) * p1gs + os.oscp(p2fs, 2.966518) * p2gs + os.oscp(p3fs, 3.533072) * p3gs + os.oscp(p4fs, 5.582885) * p4gs + os.oscp(p5fs, 2.832772) * p5gs + os.oscp(p6fs, 1.565918) * p6gs + os.oscp(p7fs, 1.782323) * p7gs + os.oscp(p8fs, 3.481986) * p8gs + os.oscp(p9fs, 0.381723) * p9gs + os.oscp(p10fs, 5.047904) * p10gs + os.oscp(p11fs, 4.914159) * p11gs + os.oscp(p12fs, 6.263672) * p12gs + os.oscp(p13fs, 2.813259) * p13gs + os.oscp(p14fs, 0.846105) * p14gs + os.oscp(p15fs, 0.36221) * p15gs + os.oscp(p16fs, 1.361573) * p16gs + os.oscp(p17fs, 3.844196) * p17gs + os.oscp(p18fs, 1.526892) * p18gs + os.oscp(p19fs, 0.692846) * p19gs + os.oscp(p20fs, 1.34206) * p20gs + os.oscp(p21fs, 3.474533) * p21gs + os.oscp(p22fs, 0.807079) * p22gs + os.oscp(p23fs, 5.906069) * p23gs + os.oscp(p24fs, 6.205133) * p24gs + os.oscp(p25fs, 1.70427) * p25gs + os.oscp(p26fs, 4.969851) * p26gs + os.oscp(p27fs, 3.435506) * p27gs + os.oscp(p28fs, 3.38442) * p28gs + os.oscp(p29fs, 4.816593) * p29gs + os.oscp(p30fs, 1.448839) * p30gs + os.oscp(p31fs, 5.847529) * p31gs + os.oscp(p32fs, 5.446293) * p32gs;

// Gain power sum from the actual smoothed gains; equal-power norm keeps RMS constant.
sumSq = p1gs * p1gs + p2gs * p2gs + p3gs * p3gs + p4gs * p4gs + p5gs * p5gs + p6gs * p6gs + p7gs * p7gs + p8gs * p8gs + p9gs * p9gs + p10gs * p10gs + p11gs * p11gs + p12gs * p12gs + p13gs * p13gs + p14gs * p14gs + p15gs * p15gs + p16gs * p16gs + p17gs * p17gs + p18gs * p18gs + p19gs * p19gs + p20gs * p20gs + p21gs * p21gs + p22gs * p22gs + p23gs * p23gs + p24gs * p24gs + p25gs * p25gs + p26gs * p26gs + p27gs * p27gs + p28gs * p28gs + p29gs * p29gs + p30gs * p30gs + p31gs * p31gs + p32gs * p32gs;
autoNorm = min(headroom * levelTrim / sqrt(sumSq + eps), maxAutoNorm);
scale = autoNorm * norm;

// Post lowpass clamped below Nyquist, then output gain. No in-DSP softclip: at default
// headroom the analytic worst-case coherent peak is H * sqrt(32) = 0.707 for any gains
// <= 1; phase spread lowers real crest further, and the native mix clamps at +/-0.95.
lpHz = min(brightness, 0.45 * ma.SR);
process = ((partials * scale) : fi.lowpass(2, lpHz)) : *(gain);
