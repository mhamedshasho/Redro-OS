# Redro OS

**Built in Syria.**

Redro OS is an Arch Linux-based desktop operating system project focused on a practical, customizable KDE Plasma experience with a native Qt 6 Redro Control Center.

> **Development status: active development — not a stable release.** Successful main-branch ISO builds automatically publish a development prerelease with the ISO, SHA-256 checksum, and build metadata. These are experimental artifacts, not stable releases. GitHub Actions build and package the system and deploy the website; they do not run VM or hardware tests. Real boot, installation, desktop, and hardware acceptance remains separate.

## Current desktop

- **Desktop environment:** KDE Plasma on X11.
- **File manager:** Dolphin.
- **Control Center:** Native Qt 6 application with Overview, Applications, Desktop Widgets, searchable categorized System Settings, and Software Updates. System Settings launches available native KDE Plasma/Linux tools; it is not yet full Windows Settings parity. See [Control Center parity specification](docs/CONTROL_CENTER_PARITY.md).
- **Appearance:** Redro Dark and Redro Light GTK themes, Papirus icon selection, Redro KWin defaults, and Redro wallpaper.
- **Widgets:** Native Qt clock, calendar, and system-monitor widgets with show/hide controls and saved positions.
- **Welcome:** Native first-login Welcome screen with shortcuts to the Control Center, installer, and file manager. It can also be reopened from the Applications menu.
- **Regional wallpapers:** First-login setup offers all 14 Syrian governorates and an outside-Syria Redro default. Ten governorates currently have dedicated photos; Rural Damascus, Idlib, Daraa, and As-Suwayda temporarily use the Redro default until their regional photos are added.

## Included applications

The current desktop software bundle includes:

- Firefox
- GIMP
- VLC and MPV
- LibreOffice
- Thunderbird
- Evince
- File Roller and common archive tools
- Htop and Fastfetch
- Git, curl, and wget

The exact package set is defined in [the Archiso package list](iso/profile/packages.x86_64) and the Redro package dependencies. Availability may change as the project evolves.

## Software updates

The Control Center includes an initial **Software Update Center**. It uses `checkupdates` from `pacman-contrib` to list available updates from configured Arch repositories. The install action opens an KDE Plasma Terminal and runs `sudo pacman -Syu`, allowing pacman to show and confirm its transaction.

This is an initial implementation, not yet equivalent to Linux Mint Update Manager. A complete in-app transaction preview, changelog/history, automatic refresh, signed production Redro repository, and rollback service remain planned.

The target principle is **install once, update in place**: routine system updates should not require downloading a new ISO. See [the update-system design](docs/UPDATE_SYSTEM.md).

## Installer and release readiness

The live desktop provides an Install Redro OS shortcut. The current installer launches Archinstall's interactive text interface; it is **not a graphical installer**. The wrapper performs Redro post-install setup after Archinstall returns, but the complete installation path still requires disposable-disk and physical-machine validation.

Do not treat the project as stable or ready for broad physical installation until the release gates in [Project Status](docs/PROJECT_STATUS.md) have been passed.

## Windows application compatibility

Wine and Bottles are planned as optional user-installed Windows-compatibility tools; neither is bundled in the default ISO. Other specialist applications remain the user's choice. See [the compatibility plan](docs/WINDOWS_APP_COMPATIBILITY.md).

## Development workflow

The project uses a living task list. **Before starting work, review [TODO.md](TODO.md); after every meaningful change, update it to reflect implemented work, new findings, blockers, and the next priority.** GitHub Actions are not used for tests; the project owner performs real runtime and hardware testing.

- [Current TODO and priorities](TODO.md)
- [Project status](docs/PROJECT_STATUS.md)
- [Roadmap](docs/ROADMAP.md)
- [Known problems](docs/KNOWN_PROBLEMS.md)
- [Fixes log](docs/FIXES.md)
- [VM test plan](docs/VM_TEST_PLAN.md)
- [Release acceptance matrix](docs/RELEASE_ACCEPTANCE_MATRIX.md)
- [Runtime QA checklist](docs/QA_CHECKLIST.md)
- [Package CI source-ref audit](docs/PACKAGE_AUDIT.md)
- [Hardware compatibility](docs/HARDWARE_COMPATIBILITY.md)
- [Live test report template](docs/LIVE_TEST_REPORT.md)
- [Signed repository operations](docs/SIGNED_REPOSITORY_OPERATIONS.md)
- [KDE Plasma desktop defaults](docs/KDE Plasma_DESKTOP_DEFAULTS.md)

## Website

- [Redro OS home](https://mhamedshasho.github.io/Redro-OS/)
- [About Redro OS](https://mhamedshasho.github.io/Redro-OS/about/)
- [Features](https://mhamedshasho.github.io/Redro-OS/features/)
- [Desktop experience](https://mhamedshasho.github.io/Redro-OS/desktop/)
- [Applications](https://mhamedshasho.github.io/Redro-OS/applications/)
- [Technology overview](https://mhamedshasho.github.io/Redro-OS/technology/)
- [Downloads](https://mhamedshasho.github.io/Redro-OS/downloads/)
- [User guide](https://mhamedshasho.github.io/Redro-OS/users/)
- [Developer portal](https://mhamedshasho.github.io/Redro-OS/developers/)
- [What's New](https://mhamedshasho.github.io/Redro-OS/updates/)
- [Wine compatibility](https://mhamedshasho.github.io/Redro-OS/wine/)
- [Project data](https://mhamedshasho.github.io/Redro-OS/data/)

## Technical references

- [Architecture](docs/ARCHITECTURE.md)
- [Bridge API](docs/BRIDGE_API.md)
- [Redro Core integration guide](docs/CORE_FOR_INTEGRATORS.md)
- [Update system design](docs/UPDATE_SYSTEM.md)
- [Windows application compatibility](docs/WINDOWS_APP_COMPATIBILITY.md)

## Design principles

1. Arch Linux foundation and native Linux system interfaces.
2. KDE Plasma remains the real desktop baseline.
3. Native Qt 6 Redro UI; no WebKit runtime in the production desktop.
4. Keep optional compatibility features such as Wine installable on demand.
5. Keep privileged operations outside the unprivileged UI bridge.
6. Prioritize session stability, recovery, hardware compatibility, accessibility, and measured performance.
7. Keep updates transparent, signed, reviewable, and independent from ISO downloads.

## Target platform

- Architecture: x86_64.
- Desktop: KDE Plasma / X11 baseline.
- Low-memory operation is a design goal, not a verified compatibility guarantee.
- No minimum RAM or GPU claim is published until measured.

## License

License selection will be made before the first public stable release.
