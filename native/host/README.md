# Redro Native Desktop

Redro OS uses the XFCE desktop environment. Redro's optional control center is a native Qt 6 Widgets application.

The production desktop does not use HTML, JavaScript, WebKit, Chromium, browser wrappers, VNC, or remote desktop streaming.

## Build dependencies

Qt 6 Base, GLib/GIO, CMake, Ninja, pkgconf, and a C/C++ compiler toolchain.

## Build

```sh
cmake -S native/host -B build/native-host -G Ninja
cmake --build build/native-host
```

## Current native features

- First-run bilingual Arabic/English welcome wizard with Syrian region selection, region descriptions, large image previews, Aleppo fallback, and Redro Dark/Light appearance selection. Dedicated illustrations are included for Rural Damascus, Daraa, As-Suwayda, and Idlib.
- Region choice updates the XFCE desktop wallpaper; appearance choice applies Redro GTK accent colors and selects Papirus-Dark or Papirus icons.
- `redro-shell --welcome` reopens the wizard; first-run completion is persisted through QSettings.

- Native Qt 6 Widgets Control Center with scrollable content, compact navigation, and dedicated Overview, Personalization, Devices, Network, Sound, Applications, Desktop Widgets, System, and About pages.
- Arabic and English interface language preference, automatic Arabic default on Arabic system locales, right-to-left layout for Arabic, and a language selector in Personalization. The selected language is persisted with QSettings and applied when the Control Center is reopened.
- Arabic localization for Control Center navigation, page headings and descriptions, common controls, application categories, system information labels, desktop widgets and XFCE settings shortcuts.
- Installed application discovery through GLib desktop-entry APIs, refreshed whenever the Applications page is opened.
- Desktop-entry themed icons are resolved through GLib and rendered in the native application list.
- Application launch by desktop-entry identifier.
- Categorized application browser with search, persistent favorites, application details, themed icons, launch actions and category filtering.
- XFCE provides the panel, session, window manager, file manager, and desktop settings.
- A Desktop Widgets page in the control center enables or disables the three Conky gadgets at the next login.
- Personalization provides persistent Redro Dark/Light appearance presets and shortcuts to native XFCE panels for wallpaper, themes and window decorations. Dedicated Devices, Network and Sound pages expose relevant live status and launch the native settings tools. System reports OS, kernel, architecture, CPU, memory, storage, uptime and battery where available.
- The live-session skeleton includes initial XFCE channel defaults: Adwaita dark GTK theme, readable Noto Sans/DejaVu fonts, Adwaita icons/cursor, four workspaces, compositing, desktop icons, and logout confirmation.
- Rust bridge-core remains a separate backend component.

## Current limitations

This is an initial native control-center implementation, not a replacement for the XFCE desktop environment. Runtime testing on a real Linux session is still required. Installer, package updater, power controls, and advanced settings are not implemented.
