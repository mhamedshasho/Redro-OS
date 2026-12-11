# Redro OS

**Built in Syria.**

Redro OS is an Arch Linux-based desktop operating system project. Its production desktop is XFCE, with a separate native Qt 6 Redro Control Center and a small Rust bridge foundation.

## Architecture

- **Base:** Arch Linux, x86_64.
- **Desktop:** XFCE on X11. XFCE owns the desktop session, panel, window manager, file manager, and settings.
- **Control Center:** Native Qt 6 Widgets application. It is not a browser wrapper.
- **Backend foundation:** Rust bridge-core request validator with a C ABI.
- **Desktop widgets:** Three independent Conky windows for clock/date, calendar, and system monitoring.
- **Website:** GitHub Pages documentation and download portal only.

The HTML/CSS/JavaScript desktop prototype is retained as a design reference. It is not the production desktop. The old GTK host source is not part of the current Qt 6 CMake target.

## Current development status

**Development phase: native desktop and backend completion. ISO builds and publishing are paused.**

Implemented foundations include:
- XFCE live-session configuration and initial user defaults.
- Native Qt 6 Control Center with Overview, application catalog, widget toggles, and XFCE settings shortcuts.
- Application discovery and launching through GLib/GIO desktop-entry APIs.
- Read-only overview information for CPU, memory, uptime, kernel, storage, battery, NetworkManager, and audio output.
- Persistent Redro Dark/Light appearance selection.
- Rust protocol v1 request validation and edge-case tests.
- Documentation for architecture, bridge security, project status, fixes, known problems, and roadmap.

Not yet complete:
- A Redro-specific XFCE panel profile is now committed; headless session and physical-hardware validation remain pending.
- Full Arabic translations and screen-by-screen RTL review.
- In-app network and audio device management.
- A running Rust bridge service and frozen response schemas.
- Qt-to-Rust end-to-end communication.
- Runtime verification in a real XFCE session and on representative hardware.
- Installer, updater, recovery, and hardware compatibility validation.

A headless XFCE session smoke test is now included in CI; it does not replace physical-hardware runtime validation. A successful CI compile or unit test is not proof of desktop runtime behavior.

## Build the native Control Center

Build dependencies: Qt 6 Base, GLib/GIO, CMake, Ninja, pkgconf, and a C/C++ compiler.

```sh
cmake -S native/host -B build/native-host -G Ninja
cmake --build build/native-host
```

## Test the Rust bridge core

```sh
cd native/bridge-core
cargo test
```

The Rust crate currently validates requests only. It is not yet a running service and is not yet integrated with the Qt frontend.

## ISO and release policy

The ISO workflow remains disabled. Do not generate or publish an ISO until:
1. The native Qt Control Center is complete and runtime-tested in XFCE.
2. The Rust service, response contract, and Qt integration are implemented and tested.
3. Application launching, settings, widgets, Arabic/English layouts, and hardware-dependent status are verified.
4. Security boundaries and failure handling are reviewed.
5. The project owner explicitly approves resuming ISO work.

The current live profile is an experimental development baseline, not a stable installer or production release.

## Project documentation

- [Architecture](docs/ARCHITECTURE.md)
- [Project status](docs/PROJECT_STATUS.md)
- [Roadmap](docs/ROADMAP.md)
- [Bridge API](docs/BRIDGE_API.md)
- [Bridge implementation status](docs/SYSTEM_BRIDGE.md)
- [Known problems](docs/KNOWN_PROBLEMS.md)
- [Verified fixes](docs/FIXES.md)
- [VM test plan](docs/VM_TEST_PLAN.md)
- [Runtime QA checklist](docs/QA_CHECKLIST.md)
- [ISO profile notes](iso/README.md)

## Project team

- **Mhamed Shasho** — creator and developer.
- **Safaa Alkadoar (صفاء القدور)** — acknowledged with love and gratitude.
- **Husain Sha Sho (حسين شاشو)** — acknowledged with love and gratitude.

**Redro** is the project identity.

## License

License selection will be made before the first public stable release.
