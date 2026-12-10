# Redro Desktop Bridge Core

A small Rust library for validating messages received from the Redro desktop web shell.

## Scope

This crate implements protocol version 1 request parsing and strict validation only. It does not open files, execute commands, launch applications, access privileged services, or communicate with a GTK/WebKitGTK view.

## Implemented methods

- `system.getStatus` with an empty parameter object.
- `apps.list` with an empty parameter object.
- `apps.launch` with a validated `desktopId` identifier.

The application launch method only validates the identifier. A future host must resolve it against its own discovered desktop-entry catalog and launch the selected entry without passing command strings from the web UI.

## Limits

- Maximum request size: 16 KiB.
- Maximum request ID: 64 bytes.
- Desktop entry identifier: at most 255 bytes and restricted to a conservative character set.
- Unknown envelope fields and unexpected method parameters are rejected.

## Run tests

```sh
cargo test
```

This crate has not yet been compiled or tested in the Redro OS repository environment. It is deliberately isolated from GTK so its protocol logic can be tested independently before host integration.

## Continuous integration

The repository workflow at `.github/workflows/rust-bridge.yml` runs `cargo test` on pushes and pull requests that change this crate or its workflow. The workflow runs `cargo test` without `--locked` so the first CI run can generate a lockfile. The CI result must be checked before treating the crate as validated.
