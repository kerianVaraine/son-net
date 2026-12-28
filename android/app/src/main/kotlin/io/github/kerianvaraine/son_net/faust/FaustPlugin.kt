package io.github.kerianvaraine.son_net.faust

import android.util.Log
import io.flutter.embedding.engine.plugins.FlutterPlugin
import io.flutter.plugin.common.MethodCall
import io.flutter.plugin.common.MethodChannel

// Route i Faust bridge: MethodChannel "sonnet/faust" -> JNI -> libfaust_engine.so
// (Oboe output stream + generated Faust DSP voice pools, see
// android/app/src/main/cpp/faust_engine.cpp).
//
// Methods (all failures are logged as `SonNetFaust error=...` and never thrown
// back into Dart; start returns a success bool):
//   init            -> bool
//   start           -> bool
//   stop            -> bool
//   noteOn          {instrument, source, freq, velocity, decayScale, brightness} -> bool
//   setParam        {name, value} -> bool   names: masterGain, brightness, classicLp,
//                                            decayScale, trim.bar, trim.membrane, trim.classic,
//                                            barMaterial, wifiHeadroom, wifiBrightness,
//                                            pulsarExciter, pulsarQ, pulsarNoiseMix,
//                                            pulsarPulseWidth, pulsarOutLP
//   setSourceGain   {source, gain} -> bool  source 0..3 = ble/wifi/classic/cell, 4 = neutral
//   stats           -> {running, sampleRate, activeVoices, notesPlayed, notesBar,
//                       notesMembrane, notesClassic, stolen, ringDropped, wifiPeak,
//                       pulsarPeak, membranePeak, pulsarExciter, pulsarQ, pulsarNoiseMix,
//                       pulsarPulseWidth, pulsarOutLP, wifiSlots, wifiSumGain, wifiSmooth}
//
// instrument ids: 0 = bar (ble_bar2), 1 = membrane (cell_membrane),
// 2 = classic (classic_fm interim FM bell; was classic_ping).
// Per-source instrument assignment is the explicit Dart table in
// lib/engine/faust_engine.dart (FaustEngine.sourceInstrument).

private const val TAG = "SonNetFaust"
private const val METHOD_CHANNEL = "sonnet/faust"

// JNI bindings. The library is loaded lazily/once; a load failure is recorded
// in loadError (never crashes the app) and every call returns a safe fallback.
internal object FaustNative {
    @Volatile
    var loadError: String? = null
        private set

    init {
        try {
            System.loadLibrary("faust_engine")
        } catch (t: Throwable) {
            loadError = "${t.javaClass.simpleName}: ${t.message}"
        }
    }

    external fun nativeInit(): Boolean
    external fun nativeStart(): Boolean
    external fun nativeStop()
    external fun nativeNoteOn(
        instrument: Int,
        source: Int,
        freq: Float,
        velocity: Float,
        decayScale: Float,
        brightness: Float,
    ): Boolean
    external fun nativeSetMasterGain(gain: Float): Boolean
    external fun nativeSetSourceGain(source: Int, gain: Float): Boolean
    external fun nativeSetParam(paramId: Int, value: Float): Boolean
    external fun nativeGetStats(): LongArray
    external fun nativeUpdateWifiPartials(freqs: FloatArray, gains: FloatArray, smooth: Float): Boolean
    external fun nativeGetWifiPartials(): FloatArray
    external fun nativeSetCellPulsar(
        active: Boolean,
        f0: Float,
        f1: Float,
        f2: Float,
        f3: Float,
        g1: Float,
        g2: Float,
        g3: Float,
        level: Float,
    ): Boolean
}

class FaustPlugin : FlutterPlugin, MethodChannel.MethodCallHandler {
    private var channel: MethodChannel? = null
    private var inited = false

    override fun onAttachedToEngine(binding: FlutterPlugin.FlutterPluginBinding) {
        channel = MethodChannel(binding.binaryMessenger, METHOD_CHANNEL).also {
            it.setMethodCallHandler(this)
        }
    }

    override fun onDetachedFromEngine(binding: FlutterPlugin.FlutterPluginBinding) {
        try {
            if (libraryAvailable()) FaustNative.nativeStop()
        } catch (_: Throwable) {
        }
        channel?.setMethodCallHandler(null)
        channel = null
    }

    private fun libraryAvailable(): Boolean = try {
        FaustNative.loadError == null
    } catch (_: Throwable) {
        false
    }

    private fun logError(what: String, detail: Any?) {
        try {
            Log.i(TAG, "error=$what ${detail.toString().replace('\n', ' ')}")
        } catch (_: Throwable) {
        }
    }

    private fun safeBool(what: String, block: () -> Boolean): Boolean {
        if (!libraryAvailable()) {
            logError(what, "library-unavailable ${FaustNative.loadError ?: "unknown"}")
            return false
        }
        return try {
            block()
        } catch (t: Throwable) {
            logError(what, "${t.javaClass.simpleName}: ${t.message}")
            false
        }
    }

    override fun onMethodCall(call: MethodCall, result: MethodChannel.Result) {
        try {
            when (call.method) {
                "init" -> result.success(initNative())
                "start" -> {
                    val ok = safeBool("start") { FaustNative.nativeStart() }
                    Log.i(TAG, "start ok=$ok")
                    result.success(ok)
                }
                "stop" -> {
                    if (libraryAvailable()) {
                        try {
                            FaustNative.nativeStop()
                        } catch (t: Throwable) {
                            logError("stop", "${t.javaClass.simpleName}: ${t.message}")
                        }
                    }
                    result.success(true)
                }
                "noteOn" -> result.success(handleNoteOn(call))
                "setParam" -> result.success(handleSetParam(call))
                "setSourceGain" -> result.success(handleSetSourceGain(call))
                "updateWifiPartials" -> result.success(handleUpdateWifiPartials(call))
                "wifiState" -> result.success(wifiStateMap())
                "setCellPulsar" -> result.success(handleSetCellPulsar(call))
                "stats" -> result.success(handleStats())
                else -> result.notImplemented()
            }
        } catch (t: Throwable) {
            logError(call.method, "${t.javaClass.simpleName}: ${t.message}")
            result.success(
                when (call.method) {
                    "stats", "wifiState" -> emptyMap<String, Any>()
                    "stop" -> true
                    else -> false
                }
            )
        }
    }

    private fun initNative(): Boolean {
        if (inited) return true
        val ok = safeBool("init") { FaustNative.nativeInit() }
        if (ok) {
            inited = true
            Log.i(TAG, "init ok=true")
        }
        return ok
    }

    private fun handleNoteOn(call: MethodCall): Boolean {
        val instrument = call.argument<Number>("instrument")?.toInt()
        val source = call.argument<Number>("source")?.toInt()
        val freq = call.argument<Number>("freq")?.toFloat()
        val velocity = call.argument<Number>("velocity")?.toFloat()
        val decayScale = call.argument<Number>("decayScale")?.toFloat()
        val brightness = call.argument<Number>("brightness")?.toFloat()
        if (instrument == null || source == null || freq == null || velocity == null ||
            decayScale == null || brightness == null
        ) {
            logError("noteOn", "missing-argument")
            return false
        }
        return safeBool("noteOn") {
            FaustNative.nativeNoteOn(instrument, source, freq, velocity, decayScale, brightness)
        }
    }

    private fun handleSetParam(call: MethodCall): Boolean {
        val name = call.argument<String>("name")
        val value = call.argument<Number>("value")?.toFloat()
        if (name == null || value == null) {
            logError("setParam", "missing-argument")
            return false
        }
        val paramId = when (name) {
            "brightness" -> 0
            "classicLp" -> 1
            "decayScale" -> 2
            "trim.bar" -> 3
            "trim.membrane" -> 4
            "trim.classic" -> 5
            "barMaterial" -> 6
            "wifiHeadroom" -> 7
            "wifiBrightness" -> 8
            "pulsarExciter" -> 9
            "pulsarQ" -> 10
            "pulsarNoiseMix" -> 11
            "pulsarPulseWidth" -> 12
            "pulsarOutLP" -> 13
            else -> -1
        }
        if (name == "masterGain") {
            return safeBool("setParam") { FaustNative.nativeSetMasterGain(value) }
        }
        if (paramId < 0) {
            logError("setParam", "unknown-param=$name")
            return false
        }
        return safeBool("setParam") { FaustNative.nativeSetParam(paramId, value) }
    }

    private fun handleSetSourceGain(call: MethodCall): Boolean {
        val source = call.argument<Number>("source")?.toInt()
        val gain = call.argument<Number>("gain")?.toFloat()
        if (source == null || gain == null) {
            logError("setSourceGain", "missing-argument")
            return false
        }
        return safeBool("setSourceGain") { FaustNative.nativeSetSourceGain(source, gain) }
    }

    private fun handleUpdateWifiPartials(call: MethodCall): Boolean {
        val freqsArg = call.argument<List<Any?>>("freqs")
        val gainsArg = call.argument<List<Any?>>("gains")
        val smooth = call.argument<Number>("smooth")?.toFloat() ?: 3.0f
        if (freqsArg == null || gainsArg == null) {
            logError("updateWifiPartials", "missing-argument")
            return false
        }
        val freqs = FloatArray(32)
        val gains = FloatArray(32)
        for (i in 0 until 32) {
            freqs[i] = (freqsArg.getOrNull(i) as? Number)?.toFloat() ?: 0.0f
            gains[i] = (gainsArg.getOrNull(i) as? Number)?.toFloat() ?: 0.0f
        }
        return safeBool("updateWifiPartials") {
            FaustNative.nativeUpdateWifiPartials(freqs, gains, smooth)
        }
    }

    private fun handleSetCellPulsar(call: MethodCall): Boolean {
        val active = call.argument<Boolean>("active")
        val f0 = call.argument<Number>("f0")?.toFloat()
        val f1 = call.argument<Number>("f1")?.toFloat()
        val f2 = call.argument<Number>("f2")?.toFloat()
        val f3 = call.argument<Number>("f3")?.toFloat()
        val g1 = call.argument<Number>("g1")?.toFloat()
        val g2 = call.argument<Number>("g2")?.toFloat()
        val g3 = call.argument<Number>("g3")?.toFloat()
        val level = call.argument<Number>("level")?.toFloat()
        if (active == null || f0 == null || f1 == null || f2 == null || f3 == null ||
            g1 == null || g2 == null || g3 == null || level == null
        ) {
            logError("setCellPulsar", "missing-argument")
            return false
        }
        return safeBool("setCellPulsar") {
            FaustNative.nativeSetCellPulsar(active, f0, f1, f2, f3, g1, g2, g3, level)
        }
    }

    private fun wifiStateMap(): Map<String, Any> {
        if (!libraryAvailable()) return emptyMap()
        return try {
            val a = FaustNative.nativeGetWifiPartials()
            if (a.size < 67) return emptyMap()
            val freqs = ArrayList<Double>(32)
            val gains = ArrayList<Double>(32)
            for (i in 0 until 32) {
                freqs.add(a[3 + i].toDouble())
                gains.add(a[3 + 32 + i].toDouble())
            }
            hashMapOf(
                "slots" to a[0].toInt(),
                "sumGain" to a[1].toDouble(),
                "smooth" to a[2].toDouble(),
                "freqs" to freqs,
                "gains" to gains,
            )
        } catch (t: Throwable) {
            logError("wifiState", "${t.javaClass.simpleName}: ${t.message}")
            emptyMap()
        }
    }

    private fun handleStats(): Map<String, Any> {
        if (!libraryAvailable()) return emptyMap()
        return try {
            val a = FaustNative.nativeGetStats()
            if (a.size < 9) return emptyMap()
            val wifi = wifiStateMap()
            hashMapOf(
                "running" to (a[0] != 0L),
                "sampleRate" to a[1].toInt(),
                "activeVoices" to a[2].toInt(),
                "notesPlayed" to a[3].toInt(),
                "notesBar" to a[4].toInt(),
                "notesMembrane" to a[5].toInt(),
                "notesClassic" to a[6].toInt(),
                "stolen" to a[7].toInt(),
                "ringDropped" to a[8].toInt(),
                "wifiPeak" to (if (a.size >= 10) a[9].toDouble() / 1000000.0 else 0.0),
                "pulsarPeak" to (if (a.size >= 11) a[10].toDouble() / 1000000.0 else 0.0),
                "membranePeak" to (if (a.size >= 12) a[11].toDouble() / 1000000.0 else 0.0),
                "pulsarExciter" to (if (a.size >= 17) a[12].toDouble() / 1000.0 else 2.0),
                "pulsarQ" to (if (a.size >= 17) a[13].toDouble() / 1000.0 else 5.0),
                "pulsarNoiseMix" to (if (a.size >= 17) a[14].toDouble() / 1000.0 else 0.0),
                "pulsarPulseWidth" to (if (a.size >= 17) a[15].toDouble() / 1000.0 else 0.4),
                "pulsarOutLP" to (if (a.size >= 17) a[16].toDouble() / 1000.0 else 1200.0),
                "wifiSlots" to (wifi["slots"] ?: 0),
                "wifiSumGain" to (wifi["sumGain"] ?: 0.0),
                "wifiSmooth" to (wifi["smooth"] ?: 0.0),
            )
        } catch (t: Throwable) {
            logError("stats", "${t.javaClass.simpleName}: ${t.message}")
            emptyMap()
        }
    }
}
