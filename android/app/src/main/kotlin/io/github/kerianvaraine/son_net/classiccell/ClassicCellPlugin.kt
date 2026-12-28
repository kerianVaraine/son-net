// Legacy CDMA cell classes/constants are deprecated on API 36 but may still
// appear in getAllCellInfo() results, so they are mapped deliberately.
@file:Suppress("DEPRECATION")

package io.github.kerianvaraine.son_net.classiccell

import android.Manifest
import android.bluetooth.BluetoothAdapter
import android.bluetooth.BluetoothDevice
import android.bluetooth.BluetoothManager
import android.content.BroadcastReceiver
import android.content.Context
import android.content.Intent
import android.content.IntentFilter
import android.content.pm.PackageManager
import android.os.Build
import android.os.Handler
import android.os.Looper
import android.os.SystemClock
import android.provider.Settings
import android.telephony.CellIdentity
import android.telephony.CellIdentityCdma
import android.telephony.CellIdentityGsm
import android.telephony.CellIdentityLte
import android.telephony.CellIdentityNr
import android.telephony.CellIdentityWcdma
import android.telephony.CellInfo
import android.telephony.CellInfoCdma
import android.telephony.CellInfoGsm
import android.telephony.CellInfoLte
import android.telephony.CellInfoNr
import android.telephony.CellInfoTdscdma
import android.telephony.CellInfoWcdma
import android.telephony.TelephonyCallback
import android.telephony.TelephonyManager
import android.util.Log
import io.flutter.embedding.engine.plugins.FlutterPlugin
import io.flutter.plugin.common.EventChannel
import io.flutter.plugin.common.MethodCall
import io.flutter.plugin.common.MethodChannel

// T4: one plugin hosting both Bluetooth Classic discovery and cellular info.
//
// EventChannel "sonnet/classic_cell_events" carries maps:
//   state: {source: "classic"|"cell", kind: "state", state: <wire name>, detail: String?}
//   event: classic -> {source:"classic", kind:"event", address, rssi, deviceClass?}
//          cell    -> {source:"cell", kind:"event", identity, rssi, rat, level}
// MethodChannel "sonnet/classic_cell_methods":
//   startClassic / startCell -> returns {state, detail} (initial state)
//   stopClassic / stopCell   -> returns null
// State wire names: ready | scanning | radio-off | no-permission | throttled.
// Raw MAC / cell identity never reach logs here; Dart hashes them.

private const val EVENT_CHANNEL = "sonnet/classic_cell_events"
private const val METHOD_CHANNEL = "sonnet/classic_cell_methods"

private const val SRC_CLASSIC = "classic"
private const val SRC_CELL = "cell"

private const val STATE_READY = "ready"
private const val STATE_SCANNING = "scanning"
private const val STATE_RADIO_OFF = "radio-off"
private const val STATE_NO_PERMISSION = "no-permission"

private const val CLASSIC_RETRY_MS = 1_000L
private const val CELL_POLL_INTERVAL_MS = 5_000L
private const val CELL_CALLBACK_MIN_INTERVAL_MS = 1_000L

// Android 6+ returns this placeholder to non-system apps for adapter.address.
private const val SELF_PLACEHOLDER_ADDRESS = "02:00:00:00:00:00"
private const val SELF_STATE_THROTTLE_MS = 1_000L

private fun stateMap(state: String, detail: String?): Map<String, Any?> =
    hashMapOf("state" to state, "detail" to detail)

private fun securityDetail(e: SecurityException, fallback: String): String =
    "SecurityException: ${e.message ?: fallback}"

class ClassicCellPlugin :
    FlutterPlugin,
    MethodChannel.MethodCallHandler,
    EventChannel.StreamHandler {

    private lateinit var appContext: Context
    private lateinit var methodChannel: MethodChannel
    private lateinit var eventChannel: EventChannel
    private var eventSink: EventChannel.EventSink? = null
    private var classic: ClassicCollector? = null
    private var cell: CellCollector? = null
    private val lastStates = mutableMapOf<String, Map<String, Any?>>()

    override fun onAttachedToEngine(binding: FlutterPlugin.FlutterPluginBinding) {
        appContext = binding.applicationContext
        methodChannel = MethodChannel(binding.binaryMessenger, METHOD_CHANNEL)
        eventChannel = EventChannel(binding.binaryMessenger, EVENT_CHANNEL)
        methodChannel.setMethodCallHandler(this)
        eventChannel.setStreamHandler(this)

        classic = ClassicCollector(
            context = appContext,
            emitEvent = { map -> emit(map) },
            emitState = { state, detail -> emitState(SRC_CLASSIC, state, detail) },
        )
        cell = CellCollector(
            context = appContext,
            emitEvent = { map -> emit(map) },
            emitState = { state, detail -> emitState(SRC_CELL, state, detail) },
        )
    }

    override fun onDetachedFromEngine(binding: FlutterPlugin.FlutterPluginBinding) {
        methodChannel.setMethodCallHandler(null)
        eventChannel.setStreamHandler(null)
        classic?.stop()
        cell?.stop()
        classic = null
        cell = null
        eventSink = null
        lastStates.clear()
    }

    private fun emit(map: Map<String, Any?>) {
        eventSink?.success(map)
    }

    private fun emitState(source: String, state: String, detail: String?) {
        val map = hashMapOf<String, Any?>(
            "source" to source,
            "kind" to "state",
            "state" to state,
            "detail" to detail,
        )
        val prev = lastStates[source]
        lastStates[source] = map
        // Dedupe identical consecutive states (e.g. steady cell poll snapshots).
        if (prev != null && prev["state"] == state && prev["detail"] == detail) return
        emit(map)
    }

    override fun onMethodCall(call: MethodCall, result: MethodChannel.Result) {
        when (call.method) {
            "startClassic" -> {
                val state = classic?.start()
                    ?: stateMap(STATE_RADIO_OFF, "classic collector unavailable")
                rememberState(SRC_CLASSIC, state)
                result.success(state)
            }
            "stopClassic" -> {
                classic?.stop()
                result.success(null)
            }
            "startCell" -> {
                val state = cell?.start()
                    ?: stateMap(STATE_RADIO_OFF, "cell collector unavailable")
                rememberState(SRC_CELL, state)
                result.success(state)
            }
            "stopCell" -> {
                cell?.stop()
                result.success(null)
            }
            else -> result.notImplemented()
        }
    }

    // Record a state returned via MethodChannel so the first identical event
    // on the EventChannel is deduped and onListen replay has the latest state.
    private fun rememberState(source: String, state: Map<String, Any?>) {
        lastStates[source] = hashMapOf(
            "source" to source,
            "kind" to "state",
            "state" to state["state"],
            "detail" to state["detail"],
        )
    }

    override fun onListen(arguments: Any?, events: EventChannel.EventSink?) {
        eventSink = events
        // If Dart's start call beat the EventChannel listen handshake, replay
        // the latest known state for whichever collectors are already running.
        if (classic?.isRunning == true) lastStates[SRC_CLASSIC]?.let { events?.success(it) }
        if (cell?.isRunning == true) lastStates[SRC_CELL]?.let { events?.success(it) }
    }

    override fun onCancel(arguments: Any?) {
        eventSink = null
        classic?.stop()
        cell?.stop()
    }
}

// ---------------------------------------------------------------------------
// Bluetooth Classic discovery
// ---------------------------------------------------------------------------

internal class ClassicCollector(
    private val context: Context,
    private val emitEvent: (Map<String, Any?>) -> Unit,
    private val emitState: (String, String?) -> Unit,
) {
    private val handler = Handler(Looper.getMainLooper())
    // getSystemService(BLUETOOTH_SERVICE) returns a BluetoothManager on
    // API 18+; casting it straight to BluetoothAdapter always yielded null
    // ("bluetooth adapter unavailable" on device).
    private val adapter: BluetoothAdapter? =
        (context.getSystemService(Context.BLUETOOTH_SERVICE) as? BluetoothManager)?.adapter
            ?: (context.getSystemService(Context.BLUETOOTH_SERVICE) as? BluetoothAdapter)

    private var running = false
    private var receiverRegistered = false
    private var cycle = 0
    private var lastResult: Map<String, Any?> = stateMap(STATE_READY, "idle")

    // Automatic self-filter state: own adapter address/name (resolved safely,
    // never logged raw) and the count of discovered devices dropped as self.
    private var selfAddress: String? = null
    private var selfName: String? = null
    private var selfAddrDiag = "unresolved"
    private var selfNameDiag = "unresolved"
    private var selfLoggedSig: String? = null
    private var selfFilteredCount = 0
    private var lastSelfEmitElapsedMs = 0L

    val isRunning: Boolean get() = running

    private val retryRunnable = Runnable {
        if (running) beginCycle(emit = true)
    }

    private val receiver = object : BroadcastReceiver() {
        override fun onReceive(ctx: Context?, intent: Intent?) {
            if (!running || intent == null) return
            val action = intent.action ?: return
            try {
                when (action) {
                    BluetoothAdapter.ACTION_STATE_CHANGED -> {
                        val state = intent.getIntExtra(
                            BluetoothAdapter.EXTRA_STATE,
                            BluetoothAdapter.ERROR,
                        )
                        when (state) {
                            BluetoothAdapter.STATE_ON -> {
                                if (adapter?.isDiscovering != true) beginCycle(emit = true)
                            }
                            BluetoothAdapter.STATE_TURNING_OFF,
                            BluetoothAdapter.STATE_OFF -> {
                                handler.removeCallbacks(retryRunnable)
                                setState(STATE_RADIO_OFF, "bluetooth off", emit = true)
                            }
                        }
                    }
                    BluetoothDevice.ACTION_FOUND -> onDeviceFound(intent)
                    BluetoothAdapter.ACTION_DISCOVERY_FINISHED -> {
                        handler.removeCallbacks(retryRunnable)
                        if (running) beginCycle(emit = true)
                    }
                }
            } catch (e: SecurityException) {
                setState(
                    STATE_NO_PERMISSION,
                    securityDetail(e, "bluetooth permission denied"),
                    emit = true,
                )
                stop()
            } catch (e: Exception) {
                setState(
                    STATE_RADIO_OFF,
                    "bluetooth error: ${e.message ?: e.javaClass.simpleName}",
                    emit = true,
                )
            }
        }
    }

    fun start(): Map<String, Any?> {
        if (running) return lastResult
        if (adapter == null) {
            return setState(STATE_RADIO_OFF, "bluetooth adapter unavailable", emit = false)
        }
        if (!hasPermission()) {
            return setState(STATE_NO_PERMISSION, "missing bluetooth permission", emit = false)
        }
        running = true
        cycle = 0
        selfFilteredCount = 0
        selfLoggedSig = null
        lastSelfEmitElapsedMs = 0L
        registerReceiver()
        return beginCycle(emit = false)
    }

    fun stop() {
        if (!running && !receiverRegistered) return
        running = false
        handler.removeCallbacks(retryRunnable)
        unregisterReceiver()
        try {
            adapter?.cancelDiscovery()
        } catch (_: SecurityException) {
        } catch (_: Exception) {
        }
        cycle = 0
    }

    private fun beginCycle(emit: Boolean): Map<String, Any?> {
        val a = adapter
            ?: return setState(STATE_RADIO_OFF, "bluetooth adapter unavailable", emit)
        resolveSelf()
        if (!hasPermission()) {
            return setState(STATE_NO_PERMISSION, "missing bluetooth permission", emit)
        }
        if (!a.isEnabled) {
            return setState(STATE_RADIO_OFF, "bluetooth off", emit)
        }
        handler.removeCallbacks(retryRunnable)
        val started = try {
            a.startDiscovery()
        } catch (e: SecurityException) {
            return setState(
                STATE_NO_PERMISSION,
                securityDetail(e, "bluetooth permission denied"),
                emit,
            )
        } catch (e: Exception) {
            return setState(
                STATE_RADIO_OFF,
                "bluetooth error: ${e.message ?: e.javaClass.simpleName}",
                emit,
            )
        }
        return when {
            started || a.isDiscovering -> {
                cycle += 1
                setState(
                    STATE_SCANNING,
                    "cycle $cycle discovering selfFiltered=$selfFilteredCount",
                    emit,
                )
            }
            a.isEnabled -> {
                handler.postDelayed(retryRunnable, CLASSIC_RETRY_MS)
                setState(STATE_READY, "start refused; retrying", emit)
            }
            else -> setState(STATE_RADIO_OFF, "bluetooth off", emit)
        }
    }

    private fun onDeviceFound(intent: Intent) {
        val device: BluetoothDevice? = if (Build.VERSION.SDK_INT >= 33) {
            intent.getParcelableExtra(BluetoothDevice.EXTRA_DEVICE, BluetoothDevice::class.java)
        } else {
            @Suppress("DEPRECATION")
            intent.getParcelableExtra(BluetoothDevice.EXTRA_DEVICE)
        }
        if (device == null) return
        val rssi = intent.getShortExtra(BluetoothDevice.EXTRA_RSSI, Short.MIN_VALUE).toInt()
        if (rssi == Short.MIN_VALUE.toInt()) return // RSSI missing from broadcast
        val isSelf = try {
            isSelfDevice(device)
        } catch (_: Exception) {
            false
        }
        if (isSelf) {
            selfFilteredCount += 1
            emitSelfFilteredState()
            return
        }
        val address = device.address ?: return
        val deviceClass = try {
            device.bluetoothClass?.deviceClass
        } catch (_: SecurityException) {
            null
        }
        emitEvent(
            hashMapOf(
                "source" to SRC_CLASSIC,
                "kind" to "event",
                "address" to address,
                "rssi" to rssi,
                "deviceClass" to deviceClass,
            )
        )
    }

    /// Resolve the phone's own adapter identifiers (never logged raw).
    /// Diagnostic status names which API returned null/threw (e.g. under
    /// Android 12+ permission rules); never throws.
    private fun resolveSelf() {
        val a = adapter
        selfAddress = null
        selfAddrDiag = try {
            val raw = a?.address
            when {
                raw == null -> "addr=null(getAddress)"
                raw.isBlank() -> "addr=empty(getAddress)"
                raw.equals(SELF_PLACEHOLDER_ADDRESS, ignoreCase = true) ->
                    "addr=placeholder(getAddress)"
                else -> {
                    selfAddress = raw.uppercase()
                    "addr=ok(getAddress)"
                }
            }
        } catch (e: SecurityException) {
            "addr=SecurityException(getAddress)"
        } catch (e: Exception) {
            "addr=${e.javaClass.simpleName}(getAddress)"
        }
        selfName = null
        selfNameDiag = try {
            val raw = a?.name
            when {
                raw == null -> "name=null(getName)"
                raw.isBlank() -> "name=empty(getName)"
                else -> {
                    selfName = raw.trim()
                    "name=ok(getName)"
                }
            }
        } catch (e: SecurityException) {
            "name=SecurityException(getName)"
        } catch (e: Exception) {
            "name=${e.javaClass.simpleName}(getName)"
        }
        val sig = "$selfAddrDiag|$selfNameDiag"
        if (sig != selfLoggedSig) {
            selfLoggedSig = sig
            try {
                Log.i("SonifyScan", "selfFilter=classic $selfAddrDiag $selfNameDiag")
            } catch (_: Exception) {
            }
        }
    }

    private fun isSelfDevice(device: BluetoothDevice): Boolean {
        val ownAddr = selfAddress
        val ownName = selfName
        if (ownAddr == null && ownName == null) return false
        if (ownAddr != null) {
            val address = try {
                device.address
            } catch (_: SecurityException) {
                null
            } catch (_: Exception) {
                null
            }
            if (address != null && address.equals(ownAddr, ignoreCase = true)) {
                return true
            }
        }
        if (ownName != null) {
            val name = try {
                device.name
            } catch (_: SecurityException) {
                null
            } catch (_: Exception) {
                null
            }
            if (name != null && name.trim() == ownName) return true
        }
        return false
    }

    /// Throttled (~1 Hz) state refresh so the drop count appears in the
    /// existing scanning detail without flooding state lines.
    private fun emitSelfFilteredState() {
        if (!running) return
        val now = SystemClock.elapsedRealtime()
        if (now - lastSelfEmitElapsedMs < SELF_STATE_THROTTLE_MS) return
        lastSelfEmitElapsedMs = now
        setState(
            STATE_SCANNING,
            "cycle $cycle discovering selfFiltered=$selfFilteredCount",
            emit = true,
        )
    }

    private fun setState(state: String, detail: String?, emit: Boolean): Map<String, Any?> {
        val map = stateMap(state, detail)
        lastResult = map
        if (emit) emitState(state, detail)
        return map
    }

    private fun hasPermission(): Boolean {
        if (Build.VERSION.SDK_INT >= 31) {
            return granted(Manifest.permission.BLUETOOTH_SCAN) &&
                granted(Manifest.permission.BLUETOOTH_CONNECT)
        }
        return granted(Manifest.permission.ACCESS_FINE_LOCATION)
    }

    private fun granted(permission: String): Boolean =
        context.checkSelfPermission(permission) == PackageManager.PERMISSION_GRANTED

    private fun registerReceiver() {
        if (receiverRegistered) return
        val filter = IntentFilter().apply {
            addAction(BluetoothDevice.ACTION_FOUND)
            addAction(BluetoothAdapter.ACTION_DISCOVERY_FINISHED)
            addAction(BluetoothAdapter.ACTION_STATE_CHANGED)
        }
        if (Build.VERSION.SDK_INT >= 33) {
            // Must be RECEIVER_EXPORTED: ACTION_FOUND / ACTION_DISCOVERY_FINISHED
            // are sent by the separate Bluetooth process, and on Android 14+
            // RECEIVER_NOT_EXPORTED drops them (discovery then never restarts).
            context.registerReceiver(receiver, filter, Context.RECEIVER_EXPORTED)
        } else {
            context.registerReceiver(receiver, filter)
        }
        receiverRegistered = true
    }

    private fun unregisterReceiver() {
        if (!receiverRegistered) return
        receiverRegistered = false
        try {
            context.unregisterReceiver(receiver)
        } catch (_: IllegalArgumentException) {
        }
    }
}

// ---------------------------------------------------------------------------
// Cellular info (TelephonyManager)
// ---------------------------------------------------------------------------

internal class CellCollector(
    private val context: Context,
    private val emitEvent: (Map<String, Any?>) -> Unit,
    private val emitState: (String, String?) -> Unit,
) {
    private val handler = Handler(Looper.getMainLooper())
    private val telephony: TelephonyManager? =
        context.getSystemService(Context.TELEPHONY_SERVICE) as? TelephonyManager
    private val hasTelephony: Boolean =
        context.packageManager.hasSystemFeature(PackageManager.FEATURE_TELEPHONY)

    private var running = false
    private var telephonyCallback: Any? = null
    private var lastCallbackEmitMs = 0L
    private var lastResult: Map<String, Any?> = stateMap(STATE_READY, "idle")

    val isRunning: Boolean get() = running

    private val pollRunnable = object : Runnable {
        override fun run() {
            if (!running) return
            pollOnce(emitStateEvent = true)
            if (running) handler.postDelayed(this, CELL_POLL_INTERVAL_MS)
        }
    }

    fun start(): Map<String, Any?> {
        if (running) return lastResult
        val tm = telephony
        if (!hasTelephony || tm == null) {
            return setState(STATE_RADIO_OFF, "telephony not supported", emit = false)
        }
        if (!hasLocationPermission()) {
            return setState(STATE_NO_PERMISSION, "location permission required", emit = false)
        }
        running = true
        registerTelephonyCallback(tm)
        val result = pollOnce(emitStateEvent = false)
        if (running) handler.postDelayed(pollRunnable, CELL_POLL_INTERVAL_MS)
        return result
    }

    fun stop() {
        if (!running && telephonyCallback == null) return
        running = false
        handler.removeCallbacks(pollRunnable)
        telephony?.let { unregisterTelephonyCallback(it) }
    }

    private fun pollOnce(emitStateEvent: Boolean): Map<String, Any?> {
        val tm = telephony
        if (!hasTelephony || tm == null) {
            return setState(STATE_RADIO_OFF, "telephony not supported", emitStateEvent)
        }
        if (isAirplaneModeOn()) {
            return setState(STATE_RADIO_OFF, "airplane mode on", emitStateEvent)
        }
        val infos: List<CellInfo>? = try {
            tm.allCellInfo
        } catch (e: SecurityException) {
            running = false
            handler.removeCallbacks(pollRunnable)
            unregisterTelephonyCallback(tm)
            return setState(
                STATE_NO_PERMISSION,
                securityDetail(e, "location permission required"),
                emitStateEvent,
            )
        } catch (e: Exception) {
            return setState(
                STATE_RADIO_OFF,
                "cell info error: ${e.message ?: e.javaClass.simpleName}",
                emitStateEvent,
            )
        }
        if (infos.isNullOrEmpty()) {
            return setState(STATE_SCANNING, "no cell info (empty/restricted)", emitStateEvent)
        }
        var emitted = 0
        var registered = 0
        var skipped = 0
        for (info in infos) {
            try {
                if (info.isRegistered) registered += 1
                if (emitCell(info)) emitted += 1 else skipped += 1
            } catch (_: SecurityException) {
                skipped += 1
            } catch (_: Exception) {
                skipped += 1
            }
        }
        val detail = buildString {
            append("cells=").append(emitted)
            append(" registered=").append(registered)
            if (skipped > 0) append(" skipped=").append(skipped)
        }
        return setState(STATE_SCANNING, detail, emitStateEvent)
    }

    private fun emitCellList(infos: List<CellInfo>) {
        for (info in infos) {
            try {
                emitCell(info)
            } catch (_: SecurityException) {
            } catch (_: Exception) {
            }
        }
    }

    private fun emitCell(info: CellInfo): Boolean {
        val rat = ratOf(info)
        val strength = info.cellSignalStrength ?: return false
        val level = strength.level
        var dbm = strength.dbm
        if (dbm == CellInfo.UNAVAILABLE || dbm >= 0) {
            dbm = dbmForLevel(level) ?: return false
        }
        val identity = identityOf(info) ?: return false
        emitEvent(
            hashMapOf(
                "source" to SRC_CELL,
                "kind" to "event",
                "identity" to identity,
                "rssi" to dbm,
                "rat" to rat,
                "level" to level,
            )
        )
        return true
    }

    private fun ratOf(info: CellInfo): Int {
        return when (info) {
            is CellInfoGsm -> TelephonyManager.NETWORK_TYPE_GSM
            is CellInfoCdma -> TelephonyManager.NETWORK_TYPE_CDMA
            is CellInfoWcdma -> TelephonyManager.NETWORK_TYPE_UMTS
            is CellInfoLte -> TelephonyManager.NETWORK_TYPE_LTE
            else -> if (Build.VERSION.SDK_INT >= 29) {
                ratOfNewer(info)
            } else {
                TelephonyManager.NETWORK_TYPE_UNKNOWN
            }
        }
    }

    private fun ratOfNewer(info: CellInfo): Int = when (info) {
        is CellInfoNr -> TelephonyManager.NETWORK_TYPE_NR
        is CellInfoTdscdma -> TelephonyManager.NETWORK_TYPE_TD_SCDMA
        else -> TelephonyManager.NETWORK_TYPE_UNKNOWN
    }

    private fun identityOf(info: CellInfo): String? {
        val id: CellIdentity = try {
            info.cellIdentity ?: return null
        } catch (_: SecurityException) {
            return null
        } catch (_: Exception) {
            return null
        }
        return try {
            when (id) {
                is CellIdentityGsm -> "gsm:${id.mcc}:${id.mnc}:${id.lac}:${id.cid}"
                is CellIdentityCdma -> "cdma:${id.systemId}:${id.networkId}:${id.basestationId}"
                is CellIdentityWcdma -> "wcdma:${id.mcc}:${id.mnc}:${id.lac}:${id.cid}"
                is CellIdentityLte -> "lte:${id.mcc}:${id.mnc}:${id.tac}:${id.ci}"
                else -> if (Build.VERSION.SDK_INT >= 29) {
                    identityOfNewer(id)
                } else {
                    null
                }
            }
        } catch (_: SecurityException) {
            null
        } catch (_: Exception) {
            null
        }
    }

    private fun identityOfNewer(id: CellIdentity): String? {
        if (id !is CellIdentityNr) return null
        return "nr:${id.mccString}:${id.mncString}:${id.tac}:${id.nci}"
    }

    private fun dbmForLevel(level: Int): Int? = when (level) {
        1 -> -102
        2 -> -91
        3 -> -81
        4 -> -70
        else -> null
    }

    private fun setState(state: String, detail: String?, emit: Boolean): Map<String, Any?> {
        val map = stateMap(state, detail)
        lastResult = map
        if (emit) emitState(state, detail)
        return map
    }

    private fun hasLocationPermission(): Boolean =
        granted(Manifest.permission.ACCESS_COARSE_LOCATION) ||
            granted(Manifest.permission.ACCESS_FINE_LOCATION)

    private fun granted(permission: String): Boolean =
        context.checkSelfPermission(permission) == PackageManager.PERMISSION_GRANTED

    private fun isAirplaneModeOn(): Boolean {
        return try {
            Settings.Global.getInt(
                context.contentResolver,
                Settings.Global.AIRPLANE_MODE_ON,
                0,
            ) != 0
        } catch (_: Exception) {
            false
        }
    }

    private fun registerTelephonyCallback(tm: TelephonyManager) {
        if (Build.VERSION.SDK_INT < 31) return
        try {
            val callback = object : TelephonyCallback(), TelephonyCallback.CellInfoListener {
                override fun onCellInfoChanged(cellInfo: List<CellInfo>) {
                    if (!running) return
                    val now = SystemClock.elapsedRealtime()
                    if (now - lastCallbackEmitMs < CELL_CALLBACK_MIN_INTERVAL_MS) return
                    lastCallbackEmitMs = now
                    emitCellList(cellInfo)
                }
            }
            tm.registerTelephonyCallback(context.mainExecutor, callback)
            telephonyCallback = callback
        } catch (_: SecurityException) {
            // Callback registration is optional (may need READ_PHONE_STATE on
            // some builds); the periodic getAllCellInfo poll still runs.
            telephonyCallback = null
        } catch (_: Exception) {
            telephonyCallback = null
        }
    }

    private fun unregisterTelephonyCallback(tm: TelephonyManager) {
        val callback = telephonyCallback ?: return
        telephonyCallback = null
        if (Build.VERSION.SDK_INT >= 31 && callback is TelephonyCallback) {
            try {
                tm.unregisterTelephonyCallback(callback)
            } catch (_: Exception) {
            }
        }
    }
}
