# Redro OS live profile

This directory contains the Archiso profile for the experimental Redro OS live environment. ISO generation and publishing are currently locked and must remain disabled until the native desktop/backend completion gate is passed and the project owner approves resuming ISO work.

## Intended live desktop

- Arch Linux x86_64.
- XFCE on X11 as the actual desktop environment.
- Native Qt 6 Redro Control Center as a separate desktop application.
- Conky clock/date, calendar, and system-monitor widgets.
- NetworkManager, PipeWire/WirePlumber, firmware, Mesa, and ZRAM where included by the package profile.

The production desktop is not Openbox, GTK/WebKit, or an HTML application. The browser prototype is not shipped as the operating-system desktop.

## Current limitations

- The live profile is experimental and is not a stable release.
- There is no completed graphical disk installer.
- A Redro-specific XFCE panel profile is present. Headless session smoke testing and physical-hardware verification remain pending.
- The Qt Control Center and Conky startup behavior have not been fully validated in a real XFCE session.
- The Rust bridge is not yet a running service and is not integrated end-to-end with Qt.
- Hardware compatibility has not been established across representative systems.

## ISO workflow lock

The GitHub Actions ISO workflow is intentionally guarded by a false job condition. Do not remove that guard, add a release trigger, publish ISO artifacts, or create a GitHub Release as part of routine development.

When the owner explicitly approves ISO work, the release process must first:
1. Revalidate the profile and package list.
2. Build in CI without publishing.
3. Boot-test UEFI and BIOS modes where supported.
4. Verify the XFCE session, Control Center, network, audio, widgets, and shutdown.
5. Test installation only after an installer exists, using a disposable VM disk.
6. Review checksums, release notes, and recovery instructions.

A successful image build does not prove that the image boots or works on physical hardware.

## Diagnostics

Keep boot diagnostics available in the system journal. Quiet console output must not discard diagnostic information.
