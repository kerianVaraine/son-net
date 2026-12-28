import 'package:flutter/material.dart';
import 'package:shared_preferences/shared_preferences.dart';

import 'app_state.dart';
import 'ui/home_screen.dart';
import 'ui/theme.dart';

Future<void> main() async {
  WidgetsFlutterBinding.ensureInitialized();
  SharedPreferences? prefs;
  try {
    prefs = await SharedPreferences.getInstance();
  } catch (_) {
    prefs = null; // missing/corrupt store: defaults apply, never crash
  }
  runApp(SonNetApp(prefs: prefs));
}

class SonNetApp extends StatefulWidget {
  const SonNetApp({super.key, this.prefs});

  final SharedPreferences? prefs;

  @override
  State<SonNetApp> createState() => _SonNetAppState();
}

class _SonNetAppState extends State<SonNetApp> {
  late final AppState _state;

  @override
  void initState() {
    super.initState();
    _state = AppState(prefs: widget.prefs);
  }

  @override
  void dispose() {
    _state.dispose();
    super.dispose();
  }

  @override
  Widget build(BuildContext context) {
    return AnimatedBuilder(
      animation: _state,
      builder: (context, _) {
        return MaterialApp(
          title: 'son-net',
          debugShowCheckedModeBanner: false,
          theme: sonNetTheme(_state.themeChoice),
          home: HomeScreen(state: _state),
        );
      },
    );
  }
}
