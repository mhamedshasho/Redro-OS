# Redro Native Host

A first GTK4 + WebKitGTK 6.0 shell host for the local Redro desktop prototype.

## Dependencies

On Arch Linux, install the GTK4, WebKitGTK 6.0, CMake, Ninja, and C compiler toolchain packages from the official repositories.

## Build

From the repository root:

```sh
cmake -S native/host -B build/native-host -G Ninja -DREDRO_DATA_DIR="$PWD"
cmake --build build/native-host
```

Run from the repository root:

```sh
./build/native-host/redro-host
```

The host loads `desktop/prototype/index.html` from the local checkout.

## Application catalog scaffold

- Discovers applications through GLib's installed `GAppInfo` desktop-entry catalog.
- Excludes entries that are not intended to be displayed.
- Returns only the desktop-entry identifier, display name, and optional icon string.
- Launches only an identifier resolved against the host's current installed-application catalog.
- Does not accept executable paths or command strings from the UI.
- The catalog module is compiled into the host but is not yet exposed to the web UI; bridge integration remains a separate milestone.

## Navigation boundary

- Loads the desktop shell from a local file URI.
- Allows navigation only to resources whose canonical paths remain beneath the shell directory.
- Rejects remote URI schemes, remote file hosts, and paths outside the shell directory.
- Disables WebKit developer extras.
- Does not expose JavaScript-to-native messaging.

The path check is a development-stage boundary, not a substitute for packaging the shell into a fixed read-only data directory. Symlink behavior and the packaged installation layout still require Linux testing.

## Current limitations

- The Rust bridge validator is not linked to this host yet.
- The application catalog is not yet connected to the web UI.
- No installer, desktop entry, session integration, or ISO profile is included.
- This source has not yet been compiled on a Linux host. Validate against the installed GTK4 and WebKitGTK 6.0 development headers before treating it as build-ready.
