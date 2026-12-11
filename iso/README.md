# Redro OS live profile

This is the Archiso profile for the experimental Redro OS live environment.

## First live-image target

The current goal is a bootable x86_64 live ISO that the project owner can boot and evaluate on real hardware. This is a testing image, not a stable release.

- Base: Arch Linux and Archiso.
- Desktop: XFCE on X11.
- Control Center: native Qt 6 application, built from native/host during the ISO workflow and staged into the live image.
- Widgets: Conky clock/date, calendar, and system monitor.
- Network: NetworkManager and wpa_supplicant.
- Audio: PipeWire, pipewire-pulse, and WirePlumber.
- Graphics: Mesa, kernel drivers, and linux-firmware packages available in the Arch repositories.
- Hardware inventory: read-only redro-hardware-scan command.
- Boot targets: BIOS via Syslinux and UEFI via systemd-boot.

The live image includes the Calamares graphical installer, a Redro-branded desktop/menu launcher, a guided ext4 partitioning profile, GRUB bootloader configuration, LightDM, and a target cleanup stage. Calamares is built from a pinned upstream source archive during CI and installed into the live root. This integration is experimental: a successful ISO build does not prove that the wizard completes or that the installed system boots.

## Build behavior

The GitHub Actions workflow builds the ISO and uploads it as a workflow artifact. It does not publish a GitHub Release and does not create a stable version tag.

The workflow validates the profile and installer configuration, builds the pinned Calamares package, stages it into the live root, compiles the native Qt 6 Control Center, applies Redro GTK and installer branding, builds the ISO with mkarchiso, verifies Calamares and theme files inside the SquashFS, checks the BIOS/UEFI boot catalog, calculates SHA-256, and uploads the artifact.

A successful build proves only that the image was assembled and its boot catalog was found. It does not prove that the image boots, that all devices work, or that it is safe to install.

## Manual testing

Follow the first live test guide in docs/LIVE_TEST_GUIDE.md and record results in docs/LIVE_TEST_REPORT.md. Open Calamares and inspect its screens. Complete an install only in a disposable VM with a throwaway virtual disk; do not attach host disks.

## Known limitations

- x86_64 only.
- No certified installer behavior or first-boot result yet; VM acceptance is pending.
- No updater UI, recovery workflow, or persistence guarantee for the live session.
- Secure Boot compatibility is not verified.
- Hardware support is not yet certified. See docs/HARDWARE_COMPATIBILITY.md.
- Proprietary NVIDIA drivers are not bundled.
- The Rust bridge is not yet a running service and is not connected end-to-end to the Qt Control Center.
- Network and audio device management inside Redro Control Center is not implemented; native XFCE tools are used.
- Full Arabic translations and complete RTL review are not finished.

## Safety and data

Use the ISO as a live test image only. Do not select disk installation or partitioning workflows. There is no installer in this image. Treat the live session as temporary and keep test notes on a separate device or storage location.
