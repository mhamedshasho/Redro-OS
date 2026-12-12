# Redro Native Desktop

Redro OS uses the KDE Plasma desktop environment. Redro's optional control center is a native Qt 6 Widgets application.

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
- KDE Plasma provides the panel, session, window manager, file manager, and desktop settings.
- A Desktop Widgets page in the control center enables or disables the three Conky gadgets at the next login.
- A Desktop Settings page provides persistent Redro Dark/Light appearance presets and shortcuts to native KDE Plasma panels for wallpaper, themes, display, window manager, keyboard, mouse, power, notifications, preferred apps, session startup, accessibility, panel preferences, and Dolphin.
- The live-session skeleton includes initial KDE Plasma channel defaults: Adwaita dark GTK theme, readable Noto Sans/DejaVu fonts, Adwaita icons/cursor, four workspaces, compositing, desktop icons, and logout confirmation.
- Rust bridge-core remains a separate backend component and is tested independently.

## Current limitations

This is an initial native control-center implementation, not a replacement for the KDE Plasma desktop environment. Runtime testing on a real Linux session is still required. Installer, package updater, power controls, and advanced settings are not implemented.
