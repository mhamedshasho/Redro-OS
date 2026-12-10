# ADR 0001: Desktop Rendering Runtime

- Status: Provisional decision
- Date: 2026-12-10

## Context

Redro needs a native Linux desktop host for its HTML/CSS/JavaScript shell. The runtime must avoid an Electron process per application, support ordinary Linux applications, and provide a constrained native integration boundary.

## Decision

Prototype a single GTK host using WebKitGTK. The host owns the web view and exposes a small message-based bridge through WebKit's supported user-content messaging API.

The initial desktop session remains X11 with a lightweight window manager while compatibility is evaluated. This ADR does not commit Redro to a permanent display server or window manager.

## Why this direction

- GTK integrates with the Linux desktop and its application ecosystem.
- WebKitGTK avoids bundling a separate Chromium runtime.
- A single host can present the desktop shell and lazily created application views.
- WebKit's message handler gives the host a defined boundary for validating requests.

## Trade-offs and risks

- WebKitGTK and GTK still have substantial runtime and shared-library costs.
- WebKitGTK package versions and APIs differ across major releases; the implementation must target one explicit API version.
- Some web applications may behave differently from Chromium.
- A single web process or host failure can affect the shell; recovery behavior must be designed.
- Memory usage must be measured on target hardware. No RAM target is claimed.

## Security requirements

- The web UI is untrusted input.
- Never expose arbitrary shell execution, arbitrary filesystem paths, or root privileges.
- Validate message shape, method names, parameter types, sizes, and request identifiers.
- Launch only installed desktop applications selected through an allowlist derived from desktop entries.
- Require a visible user action before launching an application.
- Keep privileged administration outside this bridge.

## Revisit when

Revisit this decision if WebKitGTK is unavailable or unstable on the target Arch Linux release, fails required web compatibility tests, or performs materially worse than a measured alternative on representative hardware.
