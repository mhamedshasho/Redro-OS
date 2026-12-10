# Redro Desktop System Bridge Contract

- Status: Design contract; not implemented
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

The host must return the same requestId and must not include stack traces, filesystem paths, secrets, or internal process details in errors.

## Initial methods

### `system.getStatus`

- Parameters: empty object.
- Purpose: return a small snapshot of non-sensitive session information, such as hostname label, desktop session type, and whether the host is in low-memory mode.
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
- Require a bounded string requestId; reject missing, duplicate-in-flight, or oversized identifiers.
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

- The isolated Rust request-validation crate is present at `native/bridge-core/`.
- It validates protocol version, request identifiers, method names, exact parameter shapes, desktop-entry identifier format, and message size.
- The validator is not yet connected to a GTK/WebKitGTK message handler.
- The crate has not yet been compiled or tested in a Linux build environment.
- No method currently performs a host operation.

The browser prototype does not implement this protocol and cannot control the host operating system. A native GTK/WebKitGTK host, catalog-backed application launcher, and passing automated tests are required before these methods are considered functional.
