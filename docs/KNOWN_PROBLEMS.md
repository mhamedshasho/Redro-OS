# Redro OS — Known Problems

Last reviewed: 2026-12-11

## Native desktop

- The Qt 6 control center has not yet been verified in a live XFCE session on physical hardware.
- Arabic locale detection switches layout direction, but a complete Arabic translation catalogue and per-screen RTL review are not finished.
- The display initializer now asks connected outputs to use their preferred native mode through XRandR instead of forcing a single fixed resolution. Multi-monitor and fractional-scaling behavior still needs visual testing.
- The Control Center exposes XFCE compositor and window-shadow controls; their persistence and behavior need live-session validation.
- A Redro-specific XFCE panel profile is now seeded in the default user configuration, but its plugin layout still needs live-session validation.
- Conky clock, calendar, and system monitor now have revised Redro styling. Control Center widget toggles persist autostart state and attempt immediate start/stop; runtime behavior still needs verification in a real XFCE login session.
- The first-run Redro welcome dialog is implemented in the Qt Control Center but has not yet been visually tested in XFCE.

- The Control Center File Manager launcher now targets Nemo. XFCE helper and XDG MIME defaults also point directory handling to Nemo.

## System status

- Battery information is available only when the kernel exposes a battery under `/sys/class/power_supply`.
- Network status depends on NetworkManager and `nmcli`; it does not replace the full network settings interface.
- Audio status depends on `wpctl` or `pactl` and an available audio server. Device switching and volume controls are not yet implemented inside Redro Control Center.

## Backend and integration

- Rust bridge-core validates protocol v1 requests and now has edge-case tests, but it is still a library rather than a running desktop service.
- Response schemas, transport lifecycle, timeout/reconnect behavior, and service error mapping remain to be finalized.
- The Qt frontend is not yet connected end-to-end to the Rust bridge. Current app listing/launch and system overview use native host-side APIs directly.
- CI compilation and unit tests do not establish end-to-end runtime correctness.

- A visible interim System Updates page launches `pkexec pacman -Syu` in XFCE Terminal. It updates installed packages from configured Arch repositories after user approval; it is not the planned graphical Redro updater and does not provide Redro repository updates.

## Release status

- ISO generation and publishing remain intentionally paused.
- Graphical updater, signed Redro repository, installer, recovery flow, and broad hardware compatibility validation are not complete.
- No stable-release or hardware-support claim should be made until the corresponding runtime tests pass.
