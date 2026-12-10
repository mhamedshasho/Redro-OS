# Redro Native Host Security Notes

## Local shell resource boundary

The GTK/WebKitGTK host loads the desktop shell from the `desktop/prototype` directory. Navigation policy must allow only local resources whose canonical paths remain beneath that directory. Reject remote URI schemes, remote file hosts, and paths outside the shell resource directory.

This is a defense-in-depth boundary for the development checkout. A release package must install the shell into a fixed, read-only directory owned by the system package. The packaged layout must be tested for symlink traversal and path canonicalization before the host is considered hardened.

## Native bridge boundary

The WebKit view exposes a `redro` message handler only in the native host. Messages are stringified JSON and pass through the Rust validator before dispatch. The host returns versioned JSON responses with generic, sanitized errors. Request identifiers are tracked within a rolling one-minute window, and accepted requests are capped at 60 per minute. The browser-only preview does not register the handler.

No arbitrary shell execution, unrestricted filesystem access, or privileged operations may be added to the web-facing bridge.
