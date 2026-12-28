package io.github.kerianvaraine.son_net

import android.app.Notification
import android.app.NotificationChannel
import android.app.NotificationManager
import android.app.PendingIntent
import android.app.Service
import android.content.Context
import android.content.Intent
import android.content.pm.ServiceInfo
import android.os.Build
import android.os.Handler
import android.os.IBinder
import android.os.Looper
import android.os.PowerManager
import android.util.Log
import io.flutter.embedding.engine.plugins.FlutterPlugin
import io.flutter.plugin.common.MethodCall
import io.flutter.plugin.common.MethodChannel

// Phase 1.5: background keep-alive for the Flutter process.
//
// Scanners, aggregator, mapper and the sound engine all stay in the Flutter
// process; this service only (a) promotes the process to a foreground service
// with an ongoing low-importance notification so the OS keeps it alive while
// the screen is locked, and (b) holds a partial wake lock so the CPU keeps
// ticking. It never touches audio or scanning itself.
//
// MethodChannel "sonnet/background": start / stop (both idempotent).
// start returns {requested, mode} and never throws to Dart. On any failure
// (SecurityException, startForeground refusal, ...) it logs
// "SonNetBackground error=..." and leaves the app running in foreground-only
// mode.

private const val TAG = "SonNetBackground"
private const val CHANNEL_ID = "sonnet_background"
private const val CHANNEL_NAME = "sonifyNets background"
private const val NOTIFICATION_ID = 4201
private const val WAKE_LOCK_TAG = "sonnet:engine"

// Wake lock safety: acquire in 10-minute slices and renew while the service is
// alive, so a crash/leak can never hold the CPU awake indefinitely.
private const val WAKE_LOCK_SLICE_MS = 10 * 60 * 1000L
private const val WAKE_LOCK_RENEW_MS = 8 * 60 * 1000L

private const val METHOD_CHANNEL = "sonnet/background"

class SonNetService : Service() {

    companion object {
        @Volatile
        var isRunning: Boolean = false
            private set
    }

    private val handler = Handler(Looper.getMainLooper())
    private var wakeLock: PowerManager.WakeLock? = null

    private val renewWakeLock = object : Runnable {
        override fun run() {
            if (!isRunning) return
            acquireWakeLock()
            handler.postDelayed(this, WAKE_LOCK_RENEW_MS)
        }
    }

    override fun onBind(intent: Intent?): IBinder? = null

    override fun onStartCommand(intent: Intent?, flags: Int, startId: Int): Int {
        // startForeground must be called promptly after startForegroundService().
        if (!promoteToForeground()) {
            releaseWakeLock()
            isRunning = false
            stopSelf()
            return START_NOT_STICKY
        }
        isRunning = true
        acquireWakeLock()
        handler.removeCallbacks(renewWakeLock)
        handler.postDelayed(renewWakeLock, WAKE_LOCK_RENEW_MS)
        return START_NOT_STICKY
    }

    override fun onDestroy() {
        handler.removeCallbacks(renewWakeLock)
        isRunning = false
        releaseWakeLock()
        try {
            stopForeground(STOP_FOREGROUND_REMOVE)
        } catch (_: Exception) {
        }
        Log.i(TAG, "SonNetBackground service=destroyed wakeLock=released notification=removed")
        super.onDestroy()
    }

    private fun foregroundTypes(): Int =
        ServiceInfo.FOREGROUND_SERVICE_TYPE_MEDIA_PLAYBACK or
            ServiceInfo.FOREGROUND_SERVICE_TYPE_CONNECTED_DEVICE

    private fun promoteToForeground(): Boolean {
        val notification = buildNotification()
        if (Build.VERSION.SDK_INT >= 29) {
            val types = foregroundTypes()
            try {
                startForeground(NOTIFICATION_ID, notification, types)
                Log.i(TAG, "SonNetBackground foreground=started types=$types")
                return true
            } catch (e: Exception) {
                Log.i(
                    TAG,
                    "SonNetBackground error=startForeground types=$types " +
                        "${e.javaClass.simpleName}: ${e.message}",
                )
                // Retry with the one type the app always qualifies for.
                try {
                    startForeground(
                        NOTIFICATION_ID,
                        notification,
                        ServiceInfo.FOREGROUND_SERVICE_TYPE_MEDIA_PLAYBACK,
                    )
                    Log.i(TAG, "SonNetBackground foreground=started type=mediaPlayback")
                    return true
                } catch (e2: Exception) {
                    Log.i(
                        TAG,
                        "SonNetBackground error=startForeground type=mediaPlayback " +
                            "${e2.javaClass.simpleName}: ${e2.message}",
                    )
                }
            }
        } else {
            try {
                startForeground(NOTIFICATION_ID, notification)
                Log.i(TAG, "SonNetBackground foreground=started type=legacy")
                return true
            } catch (e: Exception) {
                Log.i(
                    TAG,
                    "SonNetBackground error=startForeground ${e.javaClass.simpleName}: ${e.message}",
                )
            }
        }
        Log.i(TAG, "SonNetBackground error=foregroundUnavailable mode=foreground-only")
        return false
    }

    private fun buildNotification(): Notification {
        val nm = getSystemService(Context.NOTIFICATION_SERVICE) as NotificationManager
        val channel = NotificationChannel(
            CHANNEL_ID,
            CHANNEL_NAME,
            NotificationManager.IMPORTANCE_LOW,
        ).apply {
            description = "Keeps sonifyNets listening while the screen is off"
            setShowBadge(false)
            enableVibration(false)
            setSound(null, null)
        }
        nm.createNotificationChannel(channel)

        val launchIntent = packageManager.getLaunchIntentForPackage(packageName)
            ?: Intent(this, MainActivity::class.java)
        launchIntent.addFlags(
            Intent.FLAG_ACTIVITY_NEW_TASK or
                Intent.FLAG_ACTIVITY_SINGLE_TOP or
                Intent.FLAG_ACTIVITY_CLEAR_TOP,
        )
        val pending = PendingIntent.getActivity(
            this,
            0,
            launchIntent,
            PendingIntent.FLAG_UPDATE_CURRENT or PendingIntent.FLAG_IMMUTABLE,
        )

        val builder = Notification.Builder(this, CHANNEL_ID)
            .setSmallIcon(android.R.drawable.ic_btn_speak_now)
            .setContentTitle("sonifyNets listening")
            .setContentText("Listening to nearby signals — tap to open")
            .setContentIntent(pending)
            .setOngoing(true)
            .setOnlyAlertOnce(true)
            .setShowWhen(false)
            .setCategory(Notification.CATEGORY_SERVICE)
            .setVisibility(Notification.VISIBILITY_PUBLIC)
        if (Build.VERSION.SDK_INT >= 31) {
            builder.setForegroundServiceBehavior(Notification.FOREGROUND_SERVICE_IMMEDIATE)
        }
        return builder.build()
    }

    private fun acquireWakeLock() {
        try {
            val existing = wakeLock
            if (existing != null && existing.isHeld) {
                // Non-reference-counted: re-acquire extends the timeout slice.
                existing.acquire(WAKE_LOCK_SLICE_MS)
                return
            }
            val pm = getSystemService(Context.POWER_SERVICE) as PowerManager
            val wl = pm.newWakeLock(PowerManager.PARTIAL_WAKE_LOCK, WAKE_LOCK_TAG)
            wl.setReferenceCounted(false)
            wl.acquire(WAKE_LOCK_SLICE_MS)
            wakeLock = wl
            Log.i(TAG, "SonNetBackground wakeLock=acquired timeoutMs=$WAKE_LOCK_SLICE_MS")
        } catch (e: Exception) {
            Log.i(TAG, "SonNetBackground error=wakeLock ${e.javaClass.simpleName}: ${e.message}")
        }
    }

    private fun releaseWakeLock() {
        val wl = wakeLock
        wakeLock = null
        if (wl != null) {
            try {
                if (wl.isHeld) wl.release()
            } catch (_: Exception) {
            }
        }
    }
}

// Dart-facing MethodChannel: "start" / "stop" (idempotent). Registered from
// MainActivity.configureFlutterEngine like ClassicCellPlugin.
class SonNetBackgroundPlugin : FlutterPlugin, MethodChannel.MethodCallHandler {

    private lateinit var appContext: Context
    private lateinit var channel: MethodChannel

    override fun onAttachedToEngine(binding: FlutterPlugin.FlutterPluginBinding) {
        appContext = binding.applicationContext
        channel = MethodChannel(binding.binaryMessenger, METHOD_CHANNEL)
        channel.setMethodCallHandler(this)
    }

    override fun onDetachedFromEngine(binding: FlutterPlugin.FlutterPluginBinding) {
        channel.setMethodCallHandler(null)
        // Engine going away: don't leave the FGS notification/wake lock behind.
        stopService()
    }

    override fun onMethodCall(call: MethodCall, result: MethodChannel.Result) {
        when (call.method) {
            "start" -> result.success(startService())
            "stop" -> {
                stopService()
                result.success(
                    hashMapOf(
                        "requested" to false,
                        "running" to false,
                        "mode" to "stopped",
                    )
                )
            }
            else -> result.notImplemented()
        }
    }

    private fun startService(): Map<String, Any?> {
        return try {
            val intent = Intent(appContext, SonNetService::class.java)
            if (Build.VERSION.SDK_INT >= 26) {
                appContext.startForegroundService(intent)
            } else {
                appContext.startService(intent)
            }
            Log.i(TAG, "SonNetBackground request=start sent=true")
            hashMapOf(
                "requested" to true,
                "mode" to "foreground-service",
            )
        } catch (e: Exception) {
            Log.i(TAG, "SonNetBackground error=start ${e.javaClass.simpleName}: ${e.message}")
            hashMapOf(
                "requested" to false,
                "mode" to "foreground-only",
                "detail" to "${e.javaClass.simpleName}: ${e.message}",
            )
        }
    }

    private fun stopService() {
        try {
            appContext.stopService(Intent(appContext, SonNetService::class.java))
        } catch (e: Exception) {
            Log.i(TAG, "SonNetBackground error=stop ${e.javaClass.simpleName}: ${e.message}")
        }
    }
}
