# Redro OS — Known Problems

Last reviewed: 2026-12-11

## Native desktop

- The Qt 6 control center has not yet been verified in a live XFCE session on physical hardware.
- Arabic locale detection switches layout direction, but a complete Arabic translation catalogue and per-screen RTL review are not finished.
- Small-window sizing has been improved, but responsive behavior still needs visual testing at multiple resolutions and scaling factors.
- XFCE panel app launchers, clock, workspace switcher, and window list still rely on XFCE's native panel configuration; a Redro-specific panel profile has not yet been runtime-validated.
- Conky clock, calendar, and system monitor autostart entries need verification in a real XFCE login session.

## System status

- Battery information is available only when the kernel exposes a battery under `/sys/class/power_supply`.
- Network status depends on NetworkManager and `nmcli`; it does not replace the full network settings interface.
- Audio status depends on `wpctl` or `pactl` and an available audio server. Device switching and volume controls are not yet implemented inside Redro Control Center.

## Backend and integration

- Rust bridge-core validates protocol v1 requests and now has edge-case tests, but it is still a library rather than a running desktop service.
- Response schemas, transport lifecycle, timeout/reconnect behavior, and service error mapping remain to be finalized.
- The Qt frontend is not yet connected end-to-end to the Rust bridge. Current app listing/launch and system overview use native host-side APIs directly.
- CI compilation and unit tests do not establish end-to-end runtime correctness.

## Release status

- ISO generation and publishing remain intentionally paused.
- Installer, updater, recovery flow, and broad hardware compatibility validation are not complete.
- No stable-release or hardware-support claim should be made until the corresponding runtime tests pass.
