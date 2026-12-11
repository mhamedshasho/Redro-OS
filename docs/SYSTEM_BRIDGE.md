# Redro Desktop System Bridge

- Status: **validator implemented; service and frontend integration not implemented**
- Protocol: v1 request envelope
- Runtime transport: not selected or implemented
- Privileges: unprivileged user-session operations only

## Purpose

The bridge is intended to provide a narrow, versioned interface between the native Qt 6 Control Center and selected user-session services. It must not become a general-purpose shell, arbitrary file API, or privilege-escalation mechanism.

The current Rust crate validates request envelopes. The current Qt application still reads its overview data and uses GLib/GIO application discovery directly. The Qt target does not currently link the Rust crate. No end-to-end bridge communication exists yet.

## Request envelope

```json
{
  "version": 1,
  "requestId": "req-001",
  "method": "system.getStatus",
  "params": {}
}
```

The validator requires exactly the documented fields and rejects unknown envelope fields. Request size is limited to 16 KiB. Request IDs are 1–64 ASCII characters from `A-Z a-z 0-9 . _ : -`.

## Supported request methods

| Method | Parameters | Intended operation |
|---|---|---|
| `system.getStatus` | `{}` | Read-only system status snapshot |
| `apps.list` | `{}` | List visible desktop application entries |
| `apps.launch` | `{"desktopId":"org.example.App.desktop"}` | Launch an allowlisted desktop entry |

At present, these are validator-recognized request types. The Rust crate does not dispatch them. The host's existing app catalog and status readers are separate native Qt/GLib implementations.

## Response contract

The success and error response schemas are not frozen. Before implementing transport, define:
- Exact success and error envelopes.
- Stable machine-readable error codes.
- Request timeout and cancellation behavior.
- Duplicate request-ID handling and concurrency limits.
- Service startup, shutdown, unavailable, and reconnect behavior.
- Maximum response size and serialization rules.

The response must echo the request ID and protocol version. Error messages must not disclose stack traces, secrets, private filesystem paths, or process details.

## Transport decision

The production desktop must remain native Qt 6 + XFCE. Do not add WebKit message handlers, browser origins, remote web transports, VNC, or remote desktop streaming. Choose and document a local IPC mechanism before implementation; it must authenticate the local user/session, bound message sizes, and avoid accepting remote clients.

## Security requirements

- Treat all UI-originated values as untrusted.
- Never pass user-provided strings to a shell.
- Resolve application launches only through the host's current desktop-entry catalog.
- Keep all initial operations unprivileged.
- Do not expose arbitrary command execution, arbitrary file access, package-manager commands, or root access.
- Keep privileged actions in separately reviewed services with narrow authorization and explicit confirmation.
- Do not log request payloads or personal data by default.

## Implementation milestones

1. Freeze success/error response schemas and error mapping.
2. Select a local IPC transport and define its lifecycle.
3. Implement a Rust service that reuses the validator and has no arbitrary command interface.
4. Add protocol and service tests, including malformed input, unavailable services, duplicate IDs, timeouts, and permission failures.
5. Integrate the Qt frontend with the service.
6. Verify real request/response behavior in an XFCE session.
