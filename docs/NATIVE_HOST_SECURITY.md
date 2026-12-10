# Redro Native Host Security Notes

## Local shell resource boundary

The GTK/WebKitGTK host loads the desktop shell from the `desktop/prototype` directory. Navigation policy must allow only local resources whose canonical paths remain beneath that directory. Reject remote URI schemes, remote file hosts, and paths outside the shell resource directory.

This is a defense-in-depth boundary for the development checkout. A release package must install the shell into a fixed, read-only directory owned by the system package. The packaged layout must be tested for symlink traversal and path canonicalization before the host is considered hardened.

## Native bridge boundary

The WebKit view does not currently expose a JavaScript-to-native message handler. The Rust validator is a separate crate and must be connected only after request/response handling, origin restrictions, duplicate in-flight request handling, rate limits, and error sanitization are implemented and tested.

No arbitrary shell execution, unrestricted filesystem access, or privileged operations may be added to the web-facing bridge.
