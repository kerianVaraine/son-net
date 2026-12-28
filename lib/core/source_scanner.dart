// Frozen contract: per-source scanner interface.
// Each scanner lives in its own file under lib/scanners/ so parallel tasks
// don't edit the same module. The scanner emits SignalEvents and reports its
// own status changes (throttled / radio-off / scanning). It knows nothing
// about audio.

import 'dart:async';

import 'signal_event.dart';
import 'source_status.dart';

typedef ScannerStateCallback = void Function(SourceState state, {String? detail});

abstract class SourceScanner {
  /// Which source this scanner serves.
  SourceId get source;

  /// Unified event stream; AppState forwards these into the Aggregator.
  Stream<SignalEvent> get events;

  /// AppState installs a callback so the scanner can surface states such as
  /// [SourceState.throttled] or [SourceState.radioOff].
  set onState(ScannerStateCallback? callback);

  /// Begin scanning (called only after permissions are granted).
  Future<void> start();

  /// Stop scanning and release platform listeners.
  Future<void> stop();

  /// Final cleanup (called on app dispose).
  Future<void> dispose() async {}
}
