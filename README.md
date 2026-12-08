# Testudos Examples

Example Qt applications for [Testudos](https://testudos.io), the GUI test automation tool for Qt.

The apps cover Qt Quick, Qt Widgets and hybrid user interfaces, and show how to make an app ready for testing with Testudos.

**See examples in action:** [download Testudos](https://testudos.io/download) and run them yourself.

## Apps

| Folder | UI | What it shows |
|---|---|---|
| `qml_app` | Qt Quick (QML) | Buttons, signals, inputs, object search, mouse and drag, C++ objects exposed to QML, app arguments, popups and windows, list views |
| `widgets_cpp_app` | Qt Widgets, written in C++ | The same pages as `qml_app`, built with widgets |
| `widgets_ui_app` | Qt Widgets, from Designer `.ui` forms | The same pages again, built from `.ui` forms |
| `hybrid_app` | Qt Widgets with embedded QML | QML inside `QQuickWidget`, inside window containers, on a lazily loaded tab, and in a scroll area |

The `common` folder holds code shared by the apps, such as a C++ object exposed to QML and custom widgets.

## Requirements

- Qt 6 (tested with Qt 6.8)
- CMake 3.16 or newer
- A C++17 compiler

Qt modules used:

- `qml_app`: Core, Gui, Qml, Quick
- `widgets_cpp_app`, `widgets_ui_app`: Core, Gui, Network, Widgets
- `hybrid_app`: Core, Gui, Network, Qml, Quick, QuickWidgets, Widgets

## Build

Each app builds on its own. For example, `qml_app`:

```bash
cmake -S qml_app -B build/qml_app -DCMAKE_PREFIX_PATH=<path-to-Qt>
cmake --build build/qml_app --config Release
```

`<path-to-Qt>` is your Qt installation, for example `~/Qt/6.8.3/gcc_64` on Linux or `C:/Qt/6.8.3/msvc2022_64` on Windows.

For the other apps, replace `qml_app` with `widgets_cpp_app`, `widgets_ui_app` or `hybrid_app`.

You can also open an app's `CMakeLists.txt` in Qt Creator and build it from there.

## License

[MIT](LICENSE)
