# Redro Native Desktop

Redro OS uses the LXQt desktop environment as its desktop foundation. Redro's own control center is a native Qt 6 Widgets application.

The production desktop does not use HTML, JavaScript, WebKit, Chromium, browser wrappers, VNC, or remote desktop streaming.

## Build dependencies

Qt 6 Base, GLib/GIO, CMake, Ninja, pkgconf, and a C/C++ compiler toolchain.

## Build

```sh
cmake -S native/host -B build/native-host -G Ninja
cmake --build build/native-host
```

## Current native features

- Native Qt 6 Widgets application.
- Installed application discovery through GLib desktop-entry APIs.
- Application launch by desktop-entry identifier.
- LXQt provides the panel, session, window manager integration, file manager, and desktop settings.
- Rust bridge-core remains a separate backend component and is tested independently.

## Current limitations

This is an initial native control-center implementation, not a replacement for the LXQt desktop environment. Runtime testing on a real Linux session is still required. Installer, package updater, power controls, and advanced settings are not implemented.
