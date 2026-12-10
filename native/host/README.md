# Redro Native Host

A native GTK4 desktop application for Redro OS. The production host does not embed a browser engine and does not load HTML, CSS, or JavaScript as its desktop interface.

## Build dependencies

GTK4, JSON-GLib, CMake, Ninja, Rust, pkgconf, and a C compiler toolchain.

## Build

```sh
cargo build --release --manifest-path native/bridge-core/Cargo.toml
cmake -S native/host -B build/native-host -G Ninja -DREDRO_DATA_DIR="$PWD"
cmake --build build/native-host
```

## Run

```sh
./build/native-host/redro-host
```

## Current native features

- Native GTK4 window and navigation.
- System overview with memory, root storage, and kernel information.
- Installed application discovery through GLib desktop-entry APIs.
- Application search and launch by validated desktop-entry identifier.
- Rust bridge-core request validation remains the protocol security boundary.
- No WebKit, browser runtime, remote UI, arbitrary shell command, or privileged package operations.

## Current limitations

This is the first native UI implementation. Runtime testing on an actual Linux desktop is still required. Installer, package updater, power controls, and advanced settings are not implemented.
