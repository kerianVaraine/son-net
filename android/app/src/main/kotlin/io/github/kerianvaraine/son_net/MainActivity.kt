package io.github.kerianvaraine.son_net

import io.github.kerianvaraine.son_net.classiccell.ClassicCellPlugin
import io.github.kerianvaraine.son_net.faust.FaustPlugin
import io.flutter.embedding.android.FlutterActivity
import io.flutter.embedding.engine.FlutterEngine

class MainActivity : FlutterActivity() {
    override fun configureFlutterEngine(flutterEngine: FlutterEngine) {
        super.configureFlutterEngine(flutterEngine)
        flutterEngine.plugins.add(ClassicCellPlugin())
        flutterEngine.plugins.add(SonNetBackgroundPlugin())
        flutterEngine.plugins.add(FaustPlugin())
    }
}
