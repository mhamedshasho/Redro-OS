# Redro OS — Project Status

## Implemented foundations
- Archiso live profile and CI workflow for an x86_64 evaluation image.
- Native XFCE X11 session packages are now the live desktop foundation: XFCE session, panel, settings, desktop, window manager, application finder, Thunar, and XFCE Terminal.
- The live user setup starts Xorg with startx and launches XFCE through a D-Bus session; it does not launch the HTML/WebKit desktop.
- NetworkManager, hardware inventory tools, Mesa, firmware, CPU microcode, and ZRAM are included in the live profile.
- Repository-root Redro artwork is copied into the ISO: the logo is installed as the XFCE live wallpaper and `/usr/share/pixmaps/redro-logo.png`; the supplied icon contact sheet is preserved at `/usr/share/redro/branding/redro-icon-sheet.jpeg` for later individual icon extraction.
- Read-only `redro-hardware-scan` helper inventories PCI graphics/network/audio, USB devices, block storage, network interfaces, and kernel details.
- CI smoke test executes the read-only scanner and validates the native XFCE session configuration.
- Installer research covering Archinstall, Calamares, and Fedora Anaconda is recorded in `docs/DISTRO_RESEARCH.md`.

## Explicitly not part of the live desktop
- The previous GTK4/WebKitGTK host and browser-based desktop prototype are not installed or launched by the live ISO build.
- The HTML prototype and boot simulation are not the operating system and must not be used as evidence of a working Linux desktop.
- No AI components are included in the initial ISO.

## Fixes and safeguards
- The live session uses an unprivileged ephemeral `redro` account with a locked password and automatic tty1 login.
- The hardware scanner is read-only and does not install drivers or modify partitions.
- The ISO workflow validates required native desktop packages, session startup configuration, ISO format, BIOS/UEFI boot catalog entries, checksum generation, and artifact upload.
- These CI checks do not replace a real QEMU or physical boot test.

## Known problems and required fixes

| Problem | Required fix / verification |
|---|---|
| Native XFCE packages and startup are configured, but the rebuilt ISO has not yet been boot-tested. | Boot the new image in BIOS and UEFI VMs; verify XFCE, input devices, audio, network, and session logs. |
| No graphical installer exists yet; the current ISO remains live-only. | Verify Calamares packaging and modules for Arch, integrate a branded configuration, then test full installation and first boot in disposable VMs. |
| Hardware support is not established. | Test graphics, Wi-Fi, audio, storage, and session behavior on representative devices. |
| 2 GB RAM operation is unverified. | Measure idle and workload memory; do not advertise compatibility until supported by results. |
| No graphical package updater exists yet. | Implement signed metadata, visible changelogs, transaction previews, and a narrowly scoped privileged service. |

## Release and ISO policy
Routine updates should use signed package repositories. A new ISO is reserved for initial installation, recovery, and major milestones where a consolidated image is useful. Every successful ISO build from the main branch is automatically published as a GitHub pre-release with its ISO, SHA-256 checksum, build number, commit, and testing warning. Pull-request builds remain temporary CI artifacts and are not published. A stable release still requires explicit validation and a deliberate release decision.

## Future direction
1. Boot-test the native XFCE image in BIOS and UEFI.
2. Build and validate a dedicated graphical installer.
3. Extract and map the supplied icon contact sheet into a proper native icon theme; then add a Redro GTK theme and refined panel layout.
4. Implement secure in-place updates with changelogs and update history.
5. Test low-memory and modern hardware and publish measured results.

## Costs
The project currently relies on GitHub repository hosting, GitHub Pages, Actions, and Releases. Availability, quotas, artifact retention, and storage limits depend on GitHub's current plan and policies. Practical costs include developer time, electricity, internet access, and test hardware. No paid subscription or user fee is currently announced.

## Team
- **Mhamed Shasho** — project creator.
- **Safaa Alkadoar (صفاء القدور)** — mother; acknowledged with love and gratitude.
- **Husain Sha Sho (حسين شاشو)** — father; acknowledged with love and gratitude.

**Redro** is the project/team identity. The family acknowledgements do not imply technical roles or endorsements beyond what is stated here.
