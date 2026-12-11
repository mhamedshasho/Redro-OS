# Redro OS

**Built in Syria.**

Redro OS is an Arch Linux-based desktop operating system project. Its desktop is XFCE on X11, with a native Qt 6 Redro Control Center and a small Rust bridge foundation.

## Latest release

**Redro OS 2026.1 — experimental x86_64**

- [Download ISO](https://github.com/mhamedshasho/Redro-OS/releases/download/v2026.1/redro-2026.1-x86_64.iso)
- [SHA-256 file](https://github.com/mhamedshasho/Redro-OS/releases/download/v2026.1/redro-2026.1-x86_64.iso.sha256)
- [Release notes and all assets](https://github.com/mhamedshasho/Redro-OS/releases/tag/v2026.1)

This release includes an experimental Calamares graphical installer. The ISO build, SquashFS content checks, BIOS/UEFI boot-catalog validation, native Qt 6 build, and CTest suite passed in CI. A complete VM installation and installed-system first boot have not yet been verified. Use a disposable VM and virtual disk only; do not install on physical hardware yet.

The custom Plymouth boot screen with the animated red progress line and changing boot-stage message is not included in 2026.1.

## Included in the image

- Arch Linux live base and XFCE desktop.
- Native Qt 6 Redro Control Center installed as the managed `redro-os` package.
- Conky clock/date, calendar, and system-monitor widgets.
- NetworkManager and wpa_supplicant.
- PipeWire and WirePlumber audio stack.
- Mesa, linux-firmware, CPU microcode, and ZRAM.
- Read-only `redro-hardware-scan` inventory command.
- BIOS and UEFI boot entries.
- Calamares graphical installer and account creation.
- Pacman configuration for the Redro testing package repository.

## Release numbering

Redro OS uses calendar-year release numbering:
- First release of 2026: `2026.1`
- Next release in the same year: `2026.2`, then `2026.3`, and so on.
- The sequence number never resets at New Year. If the sixth release is followed by a release in 2027, it becomes `2027.7`; the next is `2027.8`.

The ISO release version is separate from the internal Arch package version and package revision.

## Updates without reinstalling the ISO

The ISO is the initial bootstrap medium. The installed Redro desktop is delivered as the `redro-os` Arch package through the rolling `redro-testing` repository. After installation, routine Redro application and desktop-asset updates are delivered through:

```bash
sudo pacman -Syu
```

This updates Redro packages and the configured Arch system repositories. It does not download a new ISO.

The update repository is currently a testing channel and its package/database signatures are not yet provisioned. Do not treat it as a stable security channel. Kernel, bootloader, initramfs, installer, partitioning, or installation-layout changes may require special handling and sometimes recovery media or a new ISO. See [Update Channel](docs/UPDATE_CHANNEL.md).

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

## Live testing

- Live test guide: docs/LIVE_TEST_GUIDE.md
- Live test report: docs/LIVE_TEST_REPORT.md
- Hardware compatibility and limitations: docs/HARDWARE_COMPATIBILITY.md
- Runtime QA checklist: docs/QA_CHECKLIST.md
- Known problems: docs/KNOWN_PROBLEMS.md
- VM testing plan: docs/VM_TEST_PLAN.md

## Development status

The installer, installed-system first boot, graphical updater, rollback, package signing, full Rust service integration, complete Arabic translations, custom Plymouth splash, and broad hardware compatibility still require validation or implementation.

## Project team

- **Mhamed Shasho** — creator and developer.
- **Safaa Alkadoar (صفاء القدور)** — acknowledged with love and gratitude.
- **Husain Sha Sho (حسين شاشو)** — acknowledged with love and gratitude.

**Redro** is the project identity.

## License

License selection will be made before the first public stable release.
