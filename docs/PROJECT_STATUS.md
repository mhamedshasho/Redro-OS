# Redro OS — Project Status

## Current milestone

**Prepare the first experimental x86_64 live ISO with a graphical installer for owner-led VM and hardware evaluation.**

The ISO workflow builds a testing artifact only. It does not publish a stable release. The owner must first boot the image in a virtual machine, inspect the live desktop and installer, and validate a complete installation on a disposable virtual disk.

## Included in the development image

- Arch Linux / Archiso x86_64 base.
- XFCE desktop on X11 with Redro panel and Conky widgets.
- Native Qt 6 Redro Control Center.
- NetworkManager and wpa_supplicant.
- PipeWire, pipewire-pulse, and WirePlumber.
- Mesa, linux-firmware, CPU microcode, and ZRAM.
- Read-only hardware inventory script.
- BIOS Syslinux and UEFI systemd-boot live boot entries.
- Calamares 3.4.2 built from a pinned upstream source archive.
- Redro-branded Calamares settings, guided ext4 defaults, GRUB bootloader configuration, LightDM, and target cleanup.
- Installer launchers in the application menu and live desktop.
- Redro dark GTK styling, red-accent Control Center styling, and a branded LightDM greeter.

The Calamares integration is experimental. CI must verify that the final SquashFS contains the installer and its configuration. No complete VM installation has been performed yet.

## Update channel foundation

- [x] Version the native Redro package independently from the ISO.
- [x] Move Redro-owned desktop defaults and hardware inventory assets into the updateable package.
- [x] Keep ordinary native-app fixes on the package channel instead of rebuilding the ISO.
- [x] Add a rolling GitHub-hosted testing package repository.
- [x] Publish machine-readable update metadata with package version, archive size, SHA-256, and source commit.
- [x] Document package-based updates with pacman.
- [ ] Sign repository databases and packages and provision a trusted key.
- [ ] Integrate the repository and package into the installed-system installer.
- [ ] Add update UI, changelog, progress, failure recovery, and rollback.

## Deliberately incomplete

- Calamares final ISO verification and complete VM installation.
- Installed-system first boot, LightDM login, and live-session cleanup validation.
- Package signing and trusted-key provisioning.
- Graphical updater, rollback, and recovery workflow.
- Full Arabic translation and complete RTL review.
- Rust bridge service and Qt-to-Rust end-to-end integration.
- In-app network and audio device management.
- Certified hardware compatibility results.

## Build and test workflow

1. GitHub Actions validates the live profile and Calamares configuration.
2. It builds Calamares from the pinned upstream source archive.
3. It installs the package into the live filesystem and stages Redro branding.
4. It compiles the native Qt 6 Control Center from the same commit.
5. It builds the ISO with mkarchiso.
6. It verifies the installer executable, Calamares settings, branding, GTK theme files, and BIOS/UEFI boot catalog.
7. It calculates SHA-256 and uploads an artifact.
8. The project owner boots the image in a VM and records actual results.

CI does not perform a VM boot or a complete installation. A successful build is not proof that the installer works.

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
| Live ISO | Build pipeline prepared with installer | Produce and verify the current artifact |
| XFCE runtime | Not yet boot-tested by owner | Record panel, session, and widget behavior |
| Control Center runtime | Compiled into image; live test pending | Verify launch, pages, app catalog, and settings |
| Installer | Calamares configuration staged; VM acceptance pending | Verify wizard, safe disk defaults, installation, and first boot |
| Installed system | Cleanup, initramfs, and LightDM setup configured | Verify in a disposable VM |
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
