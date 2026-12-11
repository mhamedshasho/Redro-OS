# Arch Linux package — native Redro host

The current native application is a Qt 6 Widgets application integrated with XFCE and GLib/GIO. The older GTK4/WebKit host documentation is obsolete; the HTML desktop remains a browser preview only.

## Build

On an Arch Linux x86_64 build environment with base-devel, CMake, Ninja, Qt 6 Base, GLib 2, pkgconf, NetworkManager, PipeWire, WirePlumber, pipewire-pulse, and libpulse available as runtime dependencies:

```bash
cd native/host
cmake -S . -B build -G Ninja -DCMAKE_INSTALL_PREFIX=/usr
cmake --build build
```

The repository PKGBUILD performs the CMake/Ninja build and installs the native application and desktop entry. The current CMake target is redro-shell.

## Package workflow

The GitHub Actions workflow named **Arch Linux package** builds the Arch package and uploads it as a workflow artifact. A published package artifact is not a complete OS installer or ISO.

## Current limitations

- The Qt application still requires runtime verification inside a real XFCE session.
- The Rust bridge-core validator is not yet a running service and is not fully connected end-to-end to the Qt frontend.
- The package does not install a complete desktop session, display manager, bootloader, or operating system image.
- The installer and graphical updater are not implemented.
