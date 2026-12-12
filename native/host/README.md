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
- A Desktop Widgets page in the control center enables or disables three native Qt gadgets and starts or stops them immediately.
- A Windows-style System Settings page provides persistent Redro Dark/Light appearance presets, searchable categories, and shortcuts to concrete native KDE Plasma modules for wallpaper, themes, display, window manager, keyboard, mouse, power, notifications, Bluetooth, printers, preferred apps, session startup, accessibility, panel preferences, network details, and Dolphin.
- The live-session skeleton includes initial KDE Plasma channel defaults: Adwaita dark GTK theme, readable Noto Sans/DejaVu fonts, Adwaita icons/cursor, four workspaces, compositing, desktop icons, and logout confirmation.
- Rust bridge-core remains a separate backend component and is tested independently.

## Current limitations

This is a native control-center implementation, not a replacement for the KDE Plasma desktop environment. The layout follows the discoverability and ordering of Windows Settings while retaining real Linux/KDE actions and explicit unavailable states. Runtime testing on a real Linux session is still required; module names can vary by KDE Plasma release and hardware availability.
