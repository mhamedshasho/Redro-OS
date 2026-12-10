# Redro Desktop Bridge API — Protocol v1

## Transport and trust boundary

The current bridge-core library validates JSON request envelopes. It is not yet a running daemon and the Qt control center is not yet connected to it. Do not describe this contract as end-to-end integration.

- Encoding: UTF-8 JSON.
- Maximum message size: 16 KiB.
- Protocol version: integer `1`.
- Request identifiers: 1–64 ASCII characters from `A-Z a-z 0-9 . _ : -`.
- Unknown envelope fields are rejected.
- Unknown methods and unexpected parameters are rejected.
- The bridge is unprivileged. It must not expose arbitrary shell execution, arbitrary file access, or privileged package operations.

## Request envelope

```json
{
  "version": 1,
  "requestId": "req-001",
  "method": "system.getStatus",
  "params": {}
}
```

All four fields are required. The envelope rejects additional fields.

## Supported methods

| Method | Parameters | Purpose |
|---|---|---|
| `system.getStatus` | `{}` | Request a read-only system status snapshot. |
| `apps.list` | `{}` | Request installed desktop application entries. |
| `apps.launch` | `{"desktopId":"org.example.App.desktop"}` | Launch one desktop entry by its desktop-file identifier. |

For `apps.launch`, the identifier must end in `.desktop`, contain 1–255 bytes, and use only ASCII letters, digits, dot, underscore, plus, or hyphen. Paths and shell metacharacters are rejected.

## Validator error codes

The C ABI function `redro_bridge_validate_request` returns:

| Code | Meaning |
|---:|---|
| 0 | Valid request |
| 1 | Empty/null input or message exceeds the size limit |
| 2 | Invalid JSON |
| 3 | Invalid envelope (reserved for ABI compatibility) |
| 4 | Unsupported protocol version |
| 5 | Invalid request identifier |
| 6 | Unknown method |
| 7 | Invalid or unexpected parameters |
| 8 | Invalid desktop-entry identifier |

The Rust API exposes the more specific `ValidationError` variants. The C ABI currently uses a nonzero result for invalid input; callers must not treat a failed validation as an executable request.

## Response contract status

Response envelopes and runtime transport are not frozen yet. Before integration, define success and error response schemas, request timeout behavior, cancellation, service-unavailable behavior, and reconnect semantics. The frontend must display unavailable data as unavailable rather than fabricating a value.

## Security requirements

- Never pass user-provided strings to a shell.
- Resolve app launches only through validated desktop-entry identifiers and the desktop application catalog.
- Keep privileged actions outside this bridge and require a separately reviewed authorization design.
- Do not log message payloads or personal data by default.
