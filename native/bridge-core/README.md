# Redro Desktop Bridge Core

A Rust library that validates the Redro desktop protocol v1 request envelope. It is a backend foundation, not a running daemon or transport service.

## Current scope

Implemented:
- Bounded UTF-8 JSON request parsing.
- Protocol version validation.
- Request identifier validation.
- Exact method and parameter-shape validation.
- Desktop-entry identifier validation for application launch requests.
- C ABI validation function.
- Unit tests for valid requests and malformed, unsupported, oversized, or unsafe inputs.

Supported request methods:
- `system.getStatus` with an empty parameter object.
- `apps.list` with an empty parameter object.
- `apps.launch` with a validated `desktopId`.

The validator does not execute commands, launch applications, access files, query system services, or perform privileged operations.

## Integration status

The current Qt 6 Control Center does not yet link to or communicate with this Rust crate. The crate is tested independently. There is no running bridge service, transport lifecycle, response serializer, timeout/reconnect implementation, or end-to-end frontend/backend test yet.

Do not describe the bridge as integrated until those components exist and have been verified.

## Limits

- Maximum request size: 16 KiB.
- Maximum request identifier: 64 bytes.
- Desktop-entry identifier: at most 255 bytes and restricted to a conservative ASCII character set.
- Unknown envelope fields and unexpected method parameters are rejected.

## Run tests

```sh
cargo test
```

## Security boundaries

- Never accept shell text or arbitrary executable paths.
- Resolve application launches against the host's discovered desktop-entry catalog.
- Keep package installation, account management, partitioning, power operations, and other privileged actions outside the unprivileged bridge.
- Return generic errors; do not expose secrets, private paths, or process details.
- Treat all UI-originated input as untrusted.

See [the protocol contract](../../docs/BRIDGE_API.md) and [the implementation status](../../docs/SYSTEM_BRIDGE.md).
