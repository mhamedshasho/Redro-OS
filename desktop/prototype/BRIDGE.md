# Redro Web Bridge Client

This browser-side module exposes a deliberately small API to the desktop UI.

## API

- `window.RedroBridge.isAvailable()`
- `window.RedroBridge.getStatus()`
- `window.RedroBridge.listApps()`
- `window.RedroBridge.launchApp("org.example.App.desktop")`

Only protocol v1 methods are accepted. Application launch accepts a desktop-entry identifier, never a shell command or executable path.

## Native integration contract

The future GTK/WebKitGTK host must install a private transport adapter before the desktop UI attempts native operations. The adapter must:

1. Accept only the frozen request envelope produced by this module.
2. Serialize the envelope to the native message handler.
3. Match the response by `requestId`.
4. Reject malformed, oversized, unknown, and timed-out messages.
5. Resolve application IDs only from the host's discovered desktop-entry catalog.
6. Launch using a native desktop application API, never a shell.

The adapter hook is intentionally private and is not documented as a public UI API. The browser prototype does not attach it, so calls reject with an explicit unavailable error.

## Security boundary

This module is not a security boundary. A web page can be modified by its runtime environment. The native host must independently validate every message using the Rust bridge core.
