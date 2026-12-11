# Redro OS Graphical Installer Design

## Status

Calamares is now being integrated into the live ISO through a pinned upstream source build. The development branch contains the Redro-branded installer configuration, a desktop/menu launcher, guided partition defaults, UEFI/GRUB configuration, target cleanup, and a scoped live-session Polkit rule. The current CI build must still prove that the package is installed into the final SquashFS. No complete VM installation has been performed yet.

## User experience requirement

A normal user must be able to install Redro OS through a graphical interface. Terminal commands, shell scripts typed by the user, manual partition commands, and hand-written configuration files are not part of the supported installation experience.

The installer must use sensible defaults and automatic hardware/firmware detection, while clearly showing choices that can erase data. The installer must include a small baseline driver set and detect the target machine during installation, then install only the additional driver and firmware packages required by that hardware. Redro OS must not include an AI assistant or AI packages in the first public ISO.

## Automated package availability audit

The Arch repository availability check is retained as a guard. Redro builds Calamares 3.4.2 from its upstream release archive using a pinned SHA-256 in `iso/installer/PKGBUILD`; the build does not depend on an unpinned AUR binary. The ISO workflow installs the built package into the live root and verifies the resulting SquashFS contains the executable, Redro settings, and branding. This still does not validate a complete installation or first boot.

## Installer direction

Evaluate Calamares as the first graphical installer candidate because it is a modular Linux distribution installer with a graphical workflow. Follow its maintained upstream at https://codeberg.org/Calamares/calamares; the former GitHub repository now directs users to Codeberg. Calamares uses an ordered `settings.conf` sequence plus separate branding and module configuration. Before adopting it:
- Verify that the Calamares package and every required module are available and maintained for the chosen Arch package repositories.
- Build a minimal configuration for Redro OS.
- Confirm that it supports the selected UEFI bootloader path and the separately tested legacy BIOS path.
- Verify user creation, locale, keyboard, timezone, bootloader installation, and filesystem setup.
- Test the installer in disposable VMs before including it in a public image.

Do not build a custom partitioning engine in the Redro desktop. Reuse a maintained installer and keep the desktop/native host separate from privileged installation operations.

## First installation flow

1. Welcome screen with Redro OS identity and language selection.
2. Keyboard layout selection with a live test field.
3. Time zone selection with automatic detection and user confirmation.
4. Installation destination selection with clear disk model, size, and warning.
5. Guided installation using the whole selected disk as the simple default.
6. Advanced/manual partitioning only as an explicitly advanced path.
7. User account creation with a normal, non-root account.
8. Summary of all destructive and system-changing operations.
9. Explicit final confirmation before writing to disk.
10. Installation progress with meaningful stages and recoverable error reporting.
11. Completion screen with restart action and instruction to remove the installation media.

Every step should have clear labels, keyboard accessibility, and Arabic/English localization. The installer must never silently choose a disk or erase data.

## Live session and privilege boundary

- The live desktop should run as an unprivileged live user, not as root.
- Privileged installation actions belong to the installer and its controlled helper, not to JavaScript in the Redro desktop.
- Do not expose arbitrary shell execution or raw partition commands through the WebKit bridge.
- The installed system must create and use a normal non-root user.
- Administrative actions after installation must use a narrowly scoped authorization mechanism.

The live profile now prepares an ephemeral, unprivileged `redro` account and configures tty1 autologin. This is implemented in the ISO profile and has passed the CI image build, but the account setup and desktop login still require VM boot validation.

## Hardware detection and driver strategy

### Live ISO baseline

Keep the ISO small while retaining the hardware support needed to boot the live desktop:
- Linux kernel and initramfs with the standard in-kernel drivers.
- Mesa userspace graphics drivers for common Intel and AMD graphics.
- The Arch Linux firmware package set required for common wireless, Bluetooth, GPU, and storage devices where redistribution is supported.
- Intel and AMD CPU microcode packages for supported processor families.
- NetworkManager and wpa_supplicant for network setup during installation.
- Generic kernel modesetting rather than a collection of legacy Xorg vendor DDX drivers.

Do not put every optional vendor driver, development toolchain, printer stack, or AI component in the ISO. The first release intentionally contains no AI packages or AI assistant. Keep build dependencies in the CI builder, not in the live image.

### Installer hardware scan

The live ISO now includes `redro-hardware-scan`, a read-only inventory helper using `pciutils`, `usbutils`, `iproute2`, and `lsblk`. It reports PCI graphics, network and audio devices, USB devices, block devices, network interfaces, and kernel/architecture information. It does not install drivers or modify disks. Before installation, the future installer must consume equivalent hardware inventory using maintained system tools and kernel device metadata. Match detected hardware against the distribution repository package metadata. Show the user a short summary of detected graphics, network, audio, and storage devices, then install only the matching supported firmware and driver packages into the target system.

- Prefer in-kernel drivers and Mesa for supported Intel/AMD graphics.
- Handle NVIDIA as a separately validated path; select a driver compatible with the target kernel and GPU generation. Do not promise universal NVIDIA support without testing.
- Install firmware packages only when the hardware match requires them, where practical.
- If internet is unavailable, continue with the baseline kernel drivers and firmware included on the ISO, clearly report any devices needing additional packages, and provide a post-install driver setup path.
- Never run arbitrary downloaded driver installers or execute vendor scripts without package verification.
- Record detected devices, selected packages, and failures in an installer log that the user can export.

### Compatibility promise

No Linux distribution can honestly guarantee support for every computer. Redro should publish a tested hardware compatibility list and describe the driver system as automatic detection with best-effort package selection, not universal compatibility.

## ISO size policy

The ISO should contain only the live desktop, boot components, essential firmware, network support, installer, and recovery essentials. Use package-size reports from each CI build to identify large dependencies. Avoid removing kernel modules or firmware solely to reach a size target before testing the hardware affected. Compress the SquashFS image and compare actual output size between builds. Installer-only utilities and driver packages should be installed to the target system when needed rather than bundled wholesale in the ISO.

## Initial installation scope

The first installer release should support:
- x86_64 systems.
- UEFI installation as the primary path.
- ext4 as the initial filesystem.
- A guided whole-disk installation path.
- Normal user creation.
- Locale and keyboard configuration.
- Bootloader installation and first-boot startup.

Legacy BIOS support, encryption, advanced partition layouts, dual-boot handling, and additional filesystems must be separately tested before being advertised.

## Acceptance tests

- [ ] Installer opens from the live desktop without terminal input.
- [ ] Language and keyboard choices work in Arabic and English.
- [ ] The selected disk is identified clearly by model and capacity.
- [ ] The installer never erases a disk before an explicit final confirmation.
- [ ] Cancelling before confirmation leaves the disk unchanged.
- [ ] UEFI installation succeeds in a disposable VM.
- [ ] The installed system boots after the ISO is detached.
- [ ] The first user session is non-root.
- [x] Add a read-only live-session hardware inventory helper for PCI/USB, graphics, network, audio, and storage devices.
- [ ] Verify hardware scan identifies representative PCI/USB graphics, network, audio, and storage devices in VMs and on physical systems.
- [ ] Installer selects only matching, repository-provided driver and firmware packages.
- [ ] Installation reports missing network-dependent drivers when offline and provides a post-install path.
- [ ] Network, graphics, storage, and desktop startup work after installation.
- [ ] Installer failures are visible and do not falsely report success.
- [ ] The process is repeated from a clean VM snapshot.

## Release rule

Do not describe Redro OS as installable until the complete graphical install and first-boot path passes the VM acceptance tests. A package compiling or an ISO building is not installer validation.
