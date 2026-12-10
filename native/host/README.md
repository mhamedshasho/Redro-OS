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

## Navigation boundary

- Loads the desktop shell from a local file URI.
- Allows navigation only to resources whose canonical paths are inside `desktop/prototype`.
- Rejects non-file schemes, remote file hosts, and paths outside the shell directory.
- Disables WebKit developer extras.
- Does not expose JavaScript-to-native messaging.
- Does not launch applications, access user files, or perform privileged actions.

The path check is a development-stage boundary, not a substitute for packaging the shell into a fixed read-only system directory. Symlink behavior and the packaged installation layout still require Linux testing.

## Current limitations

- The Rust bridge validator is not linked to this host yet.
- No installer, desktop entry, session integration, or ISO profile is included.
- This source has not yet been compiled on a Linux host. Validate against the installed GTK4 and WebKitGTK 6.0 development headers before treating it as build-ready.
