# Redro OS — Project Status

## Current milestone

**Build the first experimental x86_64 live ISO for owner-led real-hardware testing.**

The project is moving from source-only development toward a bootable live test image. The ISO workflow builds an artifact only; it does not publish a release. The owner will perform the first real-machine boot and record observed results.

## Included in the live image

- Arch Linux / Archiso x86_64 base.
- XFCE desktop on X11 with the Redro panel profile.
- Native Qt 6 Redro Control Center, compiled from the current checkout during ISO creation.
- Three Conky widgets: clock/date, calendar, and system monitor.
- NetworkManager and wpa_supplicant.
- PipeWire, pipewire-pulse, and WirePlumber.
- Mesa, linux-firmware, CPU microcode, and ZRAM.
- Read-only hardware inventory script.
- BIOS Syslinux and UEFI systemd-boot live boot entries.
- Calamares 3.4.2 built from a pinned upstream release source, with Redro branding and guided installation configuration.
- GRUB, LightDM, and filesystem tools for the installed-system path.
- Redro dark GTK styling, red-accent Control Center styling, installer desktop shortcut, and branded LightDM greeter.

## Update channel foundation\n\n- [x] Version the native Redro package independently from the ISO.
- [x] Move Redro-owned desktop defaults and hardware inventory assets into the updateable package.
- [x] Keep ordinary native-app fixes on the package channel instead of rebuilding the ISO.\n- [x] Add a rolling GitHub-hosted testing package repository.\n- [x] Document package-based updates with pacman.\n- [ ] Sign repository databases and packages and provision a trusted key.\n- [ ] Integrate the repository and package into the installed-system installer.\n- [ ] Add update UI, changelog, progress, failure recovery, and rollback.\n\n## Deliberately outside this milestone

- Graphical installer: integrated in the development ISO build pipeline; final ISO verification and disposable-VM installation are still pending.
- Installed-system first boot: target cleanup, initramfs regeneration, and LightDM setup are configured but not VM-verified.
- Graphical updater, rollback, and recovery workflow: not implemented; package repository foundation exists.
- Persistent live-session storage: not guaranteed.
- Proprietary NVIDIA drivers: not bundled.
- Full Arabic translation and complete RTL review: not finished.
- Rust bridge service and Qt-to-Rust end-to-end integration: not finished.
- In-app network and audio device management: not implemented.

## Build and test workflow

1. GitHub Actions validates required profile inputs.
2. It builds the native Qt 6 Control Center from the same commit.
3. It stages the application in the live root filesystem.
4. It runs mkarchiso and checks the resulting image and BIOS/UEFI boot catalog.
5. It calculates SHA-256 and uploads an artifact.
6. The project owner downloads the artifact, boots it as a live session, and records the actual hardware results.

The CI build does not claim the ISO has been boot-tested. Physical hardware results remain unrecorded until the owner completes the live test.

## Current code foundations

- Native Qt 6 application with Overview, Applications, Desktop Widgets, and Desktop Settings pages.
- Application discovery and launch through GLib/GIO.
- Read-only system overview using kernel/system interfaces and optional native status tools.
- Persistent Redro Dark/Light preference.
- Rust bridge-core request validation and documented protocol v1 request envelope.
- XFCE panel, session, desktop, and Conky defaults.
- Automated build and source-level checks in GitHub Actions.

## Known gaps

| Area | State | Next work |
|---|---|---|
| First live ISO | Workflow prepared to build an artifact | Produce artifact and let owner boot it |
| XFCE runtime | Not verified on target hardware | Record panel, session, and widget behavior |
| Control Center runtime | Compiled into image; not yet live-tested | Verify launch, pages, app catalog, and settings |
| Graphics | Mesa and kernel stack included | Record actual adapter, driver, resolution, and acceleration |
| Network | NetworkManager and wpa_supplicant included | Verify Ethernet and Wi-Fi on target devices |
| Audio | PipeWire/WirePlumber included | Verify output, microphone, and volume controls |
| Installer | Calamares configuration staged in the ISO profile; build/VM validation pending | Verify wizard, safe disk-selection defaults, installation, and first boot in a disposable VM |
| Backend service | Rust validator only | Implement service and local IPC after live-image baseline |
| Arabic UI | RTL detection only | Complete translation and RTL review |
| Hardware support | No certified devices | Maintain the hardware compatibility report |

## Release policy

The ISO remains experimental. Calamares inclusion in the image is not proof of a safe or successful installation. No public stable release or real-hardware installation claim should be made until the VM install, first boot, recovery path, update security, and hardware limitations are validated.

## Costs

The project currently relies on GitHub repository hosting, Actions, and artifact storage. Availability, quotas, artifact retention, and storage limits depend on GitHub's current plan and policies. Practical costs include developer time, electricity, internet access, and test hardware. No paid subscription or user fee is currently announced.

## Project team

- **Mhamed Shasho** — project creator.
- **Safaa Alkadoar (صفاء القدور)** — mother; acknowledged with love and gratitude.
- **Husain Sha Sho (حسين شاشو)** — father; acknowledged with love and gratitude.

**Redro** is the project/team identity.
