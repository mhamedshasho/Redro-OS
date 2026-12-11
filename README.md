# Redro OS

**Built in Syria.**

Redro OS is an Arch Linux-based desktop operating system project. Its desktop is XFCE on X11, with a native Qt 6 Redro Control Center and a small Rust bridge foundation.

## First live ISO milestone

The current milestone is to build an experimental x86_64 live ISO so the project owner can test it on real hardware.

The image includes:
- Arch Linux live base and XFCE desktop.
- Native Qt 6 Redro Control Center, compiled from the current repository commit during the ISO build.
- Conky clock/date, calendar, and system-monitor widgets.
- NetworkManager and wpa_supplicant.
- PipeWire and WirePlumber audio stack.
- Mesa, linux-firmware, CPU microcode, and ZRAM.
- Read-only redro-hardware-scan inventory command.
- BIOS and UEFI boot entries.

**This is a live testing image, not a stable release. There is no graphical installer.** Boot it to evaluate the desktop only; do not attempt disk installation or partitioning.

The ISO workflow uploads a GitHub Actions artifact. It does not publish a GitHub Release.

## Current implementation

- XFCE is the actual desktop environment and owns the panel, session, window manager, file manager, and desktop settings.
- The Redro Control Center is a native Qt 6 Widgets application.
- Application discovery and launching use GLib/GIO desktop-entry APIs.
- The overview provides read-only CPU, memory, uptime, kernel, storage, battery, network, and audio information where available.
- Three independent Conky widgets are configured for the live-session user.
- Rust bridge-core validates protocol v1 requests, but is not yet a running service and is not connected end-to-end to Qt.
- Arabic locale detection applies RTL direction, but full Arabic translations and complete RTL review are unfinished.

## Build the native Control Center locally

    cmake -S native/host -B build/native-host -G Ninja
    cmake --build build/native-host

## Test the Rust bridge core

    cd native/bridge-core
    cargo test

## Updates without reinstalling the ISO\n\nRedro is moving toward package-based updates. The rolling `redro-testing` repository publishes versioned Arch packages; once an installed system has the repository configured and `redro-os` installed, routine Redro application fixes are delivered with `sudo pacman -Syu`. The ISO is only the initial bootstrap image. The installer is not integrated yet, and the testing repository is unsigned; see [Update Channel](docs/UPDATE_CHANNEL.md).\n\n## Live testing

- First live test guide: docs/LIVE_TEST_GUIDE.md
- Live test report: docs/LIVE_TEST_REPORT.md
- Hardware compatibility and limitations: docs/HARDWARE_COMPATIBILITY.md
- Runtime QA checklist: docs/QA_CHECKLIST.md
- Known problems: docs/KNOWN_PROBLEMS.md
- VM testing plan: docs/VM_TEST_PLAN.md

## Development status

The first live ISO is for hands-on testing. The installer, updater, recovery flow, full Rust service integration, complete Arabic translations, and broad hardware compatibility are not complete. Do not call the project stable until these areas are implemented and verified.

## Project team

- **Mhamed Shasho** — creator and developer.
- **Safaa Alkadoar (صفاء القدور)** — acknowledged with love and gratitude.
- **Husain Sha Sho (حسين شاشو)** — acknowledged with love and gratitude.

**Redro** is the project identity.

## License

License selection will be made before the first public stable release.
