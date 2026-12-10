# Redro Native Host

A GTK4 + WebKitGTK 6.0 host for the local Redro desktop shell.

## Build dependencies

On Arch Linux, install GTK4, WebKitGTK 6.0, JSON-GLib, CMake, Ninja, Rust, pkgconf, and a C compiler toolchain.

## Build

From the repository root:

```sh
cargo build --release --manifest-path native/bridge-core/Cargo.toml
cmake -S native/host -B build/native-host -G Ninja -DREDRO_DATA_DIR="$PWD"
cmake --build build/native-host
```

Run from the repository root:

```sh
./build/native-host/redro-host
```

The packaged host loads the installed desktop shell from `/usr/share/redro/desktop/prototype`.

## Native bridge

- Uses the Rust bridge-core validator before parsing and dispatching requests.
- Exposes `system.getStatus`, `apps.list`, and `apps.launch`.
- Reports hostname, kernel, memory, CPU usage, and root filesystem capacity.
- Discovers visible installed applications through GLib's desktop application catalog.
- Launches applications only by validated desktop-entry identifiers.
- Does not accept executable paths or arbitrary command strings from the UI.
- Rejects duplicate request IDs and applies a rolling request-rate limit.
- Returns structured responses to the WebKit UI.

## Navigation and WebKit boundary

- Loads the packaged desktop from a local file URI.
- Allows navigation only to canonical resources beneath the configured shell directory.
- Rejects remote URI schemes, remote file hosts, and paths outside the shell directory.
- Disables WebKit developer extras.
- Registers a dedicated `redro` script-message handler.

The UI/native boundary is intentionally narrow. Do not add arbitrary shell execution, unrestricted filesystem access, or package installation to the bridge. Privileged package operations require a separately designed authorization boundary and explicit user approval.

## Current limitations

- The host and bridge compile in CI, but VM runtime behavior still needs testing.
- The bridge has no installer, package updater, partitioning, or desktop-edition management methods.
- The live ISO is an ephemeral evaluation environment; it is not an installed persistent system.
