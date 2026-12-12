# Redro OS ISO build

This profile builds an **experimental x86_64 Redro OS 2026.5 development image**. It is intended for the project owner's real-device evaluation and is not labelled a stable release.

## Live desktop

- Archiso BIOS and UEFI boot entries.
- KDE Plasma on X11 with the native Qt 6 Redro Control Center.
- Dolphin file manager and Redro Dark/Light GTK themes.
- Native Qt clock, calendar, and system monitor widgets.
- NetworkManager, PipeWire/WirePlumber, zram, and common hardware utilities.
- Firefox, GIMP, VLC, LibreOffice, Thunderbird, MPV, Evince, and archive tools.
- An unprivileged `redro` live account with a live-session-only sudo rule.
- Redro Welcome, desktop recovery launcher, and the Archinstall-based installer entry.

The live desktop is started from tty1 using the prepared live account. The account setup service must run before getty autologin.

## Installer status

The installer currently launches Archinstall's interactive text interface. It is **not a graphical installer**. After Archinstall completes and the target is mounted at `/mnt`, the Redro wrapper installs the bundled Redro package, enables NetworkManager and SDDM, applies user defaults, and configures the GRUB theme when GRUB is present.

## Build

The build-only GitHub Actions workflow:

1. Installs Archiso and native build dependencies.
2. Builds the Redro Qt desktop package from the repository.
3. Creates a temporary local pacman repository for that package.
4. Stages the package for the post-install wrapper.
5. Builds the ISO using the repository's Archiso profile.
6. Generates a SHA-256 checksum and build information file.
7. Uploads the ISO and metadata as a GitHub Actions artifact.

GitHub Actions does not run test suites, VM boot checks, installer audits, or hardware checks. A successful image build means only that Archiso produced an image. It does not prove that the image boots or that installation works on a particular computer.

## Owner validation

The project owner performs all real testing. The image is an evaluation build; do not describe it as stable until the owner has evaluated boot, live desktop, hardware, installer, and installed-system behavior.
