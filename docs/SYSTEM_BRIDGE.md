# Redro Desktop System Bridge Contract

- Status: Source-integrated; native runtime verification pending
- Version: 0.1
- Transport target: WebKitGTK user-content message handler inside the native GTK host

## Scope

This bridge connects the Redro web shell to a small set of unprivileged, user-session operations. It is not a general operating-system API and is not a privilege-escalation mechanism.

## Message envelope

Requests use this JSON shape:

```json
{
  "version": 1,
  "requestId": "unique-client-generated-id",
  "method": "system.getStatus",
  "params": {}
}
```

Responses use:

```json
{
  "version": 1,
  "requestId": "same-id-as-request",
  "ok": true,
  "result": {}
}
```

Errors use:

```json
{
  "version": 1,
  "requestId": "same-id-as-request",
  "ok": false,
  "error": {
    "code": "INVALID_REQUEST",
    "message": "The request could not be processed."
  }
}
```

The host returns the same requestId and protocol version. Errors use a stable code and a generic message; stack traces, filesystem paths, secrets, and internal process details are not exposed.

## Initial methods

### `system.getStatus`

- Parameters: empty object.
- Purpose: return the currently implemented non-sensitive snapshot (`platform: linux`, `nativeBridge: true`). Additional session information requires separate implementation and privacy review.
- Must not expose usernames, environment variables, process command lines, or private hardware identifiers.
- No background polling is implied. The UI requests a snapshot when it needs one.

### `apps.list`

- Parameters: empty object.
- Purpose: return launchable applications discovered from visible desktop entries.
- Each item contains a stable desktop-entry identifier, display name, and optional icon name.
- Do not return arbitrary executable paths or command strings to the UI.
- Exclude hidden entries and entries marked not to display.

### `apps.launch`

- Parameters: `{ "desktopId": "validated.desktop" }`.
- Purpose: launch one application from the host's current allowlist.
- The host must resolve the identifier against its own discovered desktop-entry catalog; never trust a path or command supplied by the UI.
- The UI must invoke this only after a clear user action.
- Return a generic launch result. Do not provide arbitrary command execution.

## Validation rules

- Accept only protocol version 1.
- Require a bounded string requestId; reject missing, duplicate identifiers within the active one-minute window, or oversized identifiers.
- Reject unknown methods and unexpected parameters.
- Apply strict message-size limits.
- Treat every value from the web view as untrusted.
- Rate-limit repeated requests.
- Do not accept requests from remote origins. The host should load the packaged local shell from a controlled origin and register the bridge only for that shell.
- Never expose a method that accepts shell text, executable paths, arbitrary URLs, or unrestricted filesystem paths.

## Permissions

All initial methods run with the logged-in user's normal privileges. No method may invoke sudo, polkit authorization, or a root service. Future privileged features require a separate design, explicit user consent, and security review.

## Not included in version 0.1

- Terminal or shell access
- Arbitrary file read/write
- Package installation or removal
- Network configuration changes
- Power-off or reboot
- User/account management
- Root or administrator operations

## Implementation status

- The Rust validator in `native/bridge-core/` validates protocol version, request identifiers, method names, exact parameter shapes, desktop-entry identifier format, and message size.
- The GTK/WebKitGTK host registers the `redro` script-message handler and calls the Rust validator through a C ABI before dispatch.
- `system.getStatus`, `apps.list`, and `apps.launch` have native dispatch implementations.
- Application discovery and launch are resolved through visible `GAppInfo` desktop entries; the UI cannot supply executable paths or command strings.
- The host rejects duplicate request identifiers within its rate-limit window and limits accepted requests to 60 per minute.
- JavaScript transport tests cover successful responses, unanswered-request timeouts, transport exceptions, unknown response IDs, and browser-preview fallback. Each pending native request expires after 15 seconds so a missing host response cannot leave the UI waiting indefinitely.
- GitHub Actions builds the Rust static library and GTK/WebKitGTK native host. A successful compile does not establish runtime correctness on Arch Linux.

The browser preview remains UI-only because it has no WebKitGTK message handler. The native operations are available only when the packaged local shell is loaded by the GTK/WebKitGTK host. Actual Arch Linux session testing and application launch verification remain required.
