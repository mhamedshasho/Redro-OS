# Redro OS — Project Status

## Current milestone

**Redro OS 2026.1 experimental x86_64 ISO has been built and published.**

Release: https://github.com/mhamedshasho/Redro-OS/releases/tag/v2026.1

The release contains the bootable ISO and its SHA-256 checksum. The CI build, final SquashFS content checks, BIOS/UEFI boot-catalog validation, native Qt 6 build, and CTest suite passed. This is an experimental release, not a stable release. A complete live boot, Calamares installation, installed-system first boot, account login, and package update still require validation in a disposable VM.

## Included in the 2026.1 image

- Arch Linux / Archiso x86_64 base.
- XFCE desktop on X11 with Redro panel and Conky widgets.
- Native Qt 6 Redro Control Center installed and tracked as the `redro-os` Pacman package.
- NetworkManager and wpa_supplicant.
- PipeWire, pipewire-pulse, and WirePlumber.
- Mesa, linux-firmware, CPU microcode, and ZRAM.
- Read-only hardware inventory script.
- BIOS Syslinux and UEFI systemd-boot live boot entries.
- Calamares 3.4.2 built from a pinned upstream source archive.
- Redro `redro-os` package built from the same commit and installed into the live filesystem through Pacman.
- Redro testing repository configured for package updates.
- Redro-branded Calamares settings, guided ext4 defaults, GRUB bootloader configuration, LightDM, and target cleanup.
- Installer launchers in the application menu and live desktop.
- Redro dark GTK styling, red-accent Control Center styling, and a branded LightDM greeter.

The requested custom Plymouth splash with a moving red progress line and changing boot-stage message is not implemented in 2026.1. The LightDM account list is configured, but automatic selection of the last-used account is not runtime-verified.

## CI verification completed

- [x] Build pinned Calamares installer package.
- [x] Build versioned Redro OS package.
- [x] Build bootable Redro live ISO.
- [x] Verify Calamares executable and Redro theme/configuration inside final SquashFS.
- [x] Validate ISO image and BIOS/UEFI boot catalog.
- [x] Publish 2026.1 GitHub Release with ISO and SHA-256 asset.
- [x] Build native Qt 6 desktop.
- [x] Run native CTest suite.

ISO build run: https://github.com/mhamedshasho/Redro-OS/actions/runs/48755978050

Native build run: https://github.com/mhamedshasho/Redro-OS/actions/runs/48755977981

## Runtime acceptance still required

- [ ] Boot the live ISO in a disposable VM in BIOS mode.
- [ ] Boot the live ISO in a disposable VM in UEFI mode.
- [ ] Verify desktop, network, audio, display, and virtual-machine integration.
- [ ] Complete Calamares installation on a disposable virtual disk.
- [ ] Verify installed-system first boot and LightDM login.
- [ ] Verify account creation, password login, and last-used-account behavior.
- [ ] Verify `sudo pacman -Syu` on the installed VM.
- [ ] Record results in `docs/LIVE_TEST_REPORT.md`.

Do not install on physical hardware until the disposable-VM installation and first-boot checks pass.

## Update channel foundation

- [x] Version the native Redro package independently from the ISO.
- [x] Move Redro-owned desktop defaults and hardware inventory assets into the updateable package.
- [x] Keep ordinary native-app fixes on the package channel instead of rebuilding the ISO.
- [x] Add a rolling GitHub-hosted testing package repository.
- [x] Publish machine-readable update metadata with package version, archive size, SHA-256, and source commit.
- [x] Document package-based updates with pacman.
- [ ] Sign repository databases and packages and provision a trusted key.
- [x] Integrate the repository and `redro-os` package into the ISO's installed package database.
- [ ] Verify `pacman -Syu` on an installed VM after first boot.
- [ ] Add update UI, changelog, progress, failure recovery, and rollback.

## Deliberately incomplete

- Custom Plymouth boot splash and staged boot messages.
- Complete VM installation and installed-system acceptance.
- Last-used-account selection at LightDM.
- Package signing and trusted-key provisioning.
- Graphical updater, rollback, and recovery workflow.
- Full Arabic translation and complete RTL review.
- Rust bridge service and Qt-to-Rust end-to-end integration.
- In-app network and audio device management.
- Certified hardware compatibility results.

## Current code foundations

- Native Qt 6 application with Overview, Applications, Desktop Widgets, and Desktop Settings pages.
- Application discovery and launch through GLib/GIO.
- Read-only system overview using kernel/system interfaces and optional native status tools.
- Persistent Redro Dark/Light preference.
- Rust bridge-core request validation and documented protocol v1 request envelope.
- XFCE panel, session, desktop, and Conky defaults.
- Calamares source package, installer configuration, and live-session privilege boundary.
- Automated build and source-level checks in GitHub Actions.

## Known gaps

| Area | State | Next work |
|---|---|---|
| Live ISO | 2026.1 published; CI checks passed | Boot and test in a disposable VM |
| Boot experience | Quiet kernel parameters only | Implement and validate Redro Plymouth theme |
| XFCE runtime | Not yet boot-tested by owner | Record panel, session, and widget behavior |
| Control Center runtime | Compiled into image; live test pending | Verify launch, pages, app catalog, and settings |
| Installer | Calamares configuration staged; VM acceptance pending | Verify wizard, safe disk defaults, installation, and first boot |
| Login | LightDM account list configured | Verify account list and last-used selection |
| Installed system | Account creation and managed Redro package configured | Verify first boot, login, and package updates |
| Graphics | Mesa and kernel stack included | Record actual adapter, driver, resolution, and acceleration |
| Network | NetworkManager and wpa_supplicant included | Verify Ethernet and Wi-Fi |
| Audio | PipeWire/WirePlumber included | Verify output, microphone, and volume controls |
| Backend service | Rust validator only | Implement service and local IPC |
| Arabic UI | RTL detection only | Complete translation and RTL review |
| Hardware support | No certified devices | Maintain the hardware compatibility report |

## Release policy

Redro remains experimental. Calamares being included in an ISO is not proof of safe or successful installation. Do not install on a real machine until the installer has completed a disposable-VM test and the installed VM boots reliably. Do not call Redro stable until runtime, installer, recovery, update security, accessibility, and hardware gates are completed.

## Costs

The project currently relies on GitHub repository hosting, Actions, and artifact storage. Availability, quotas, artifact retention, and storage limits depend on GitHub's current plan and policies. Practical costs include developer time, electricity, internet access, and test hardware. No paid subscription or user fee is currently announced.

## Project team

- **Mhamed Shasho** — project creator.
- **Safaa Alkadoar (صفاء القدور)** — mother; acknowledged with love and gratitude.
- **Husain Sha Sho (حسين شاشو)** — father; acknowledged with love and gratitude.

**Redro** is the project/team identity.
