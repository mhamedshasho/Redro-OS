# Redro OS

**Built in Syria.**

Redro OS is an Arch Linux-based desktop operating system focused on a distinctive, lightweight KDE Plasma experience with a native Qt 6 Redro Control Center.

> **Development status: active migration — not a stable release.** The KDE-only desktop migration is being prepared on the `work/kde-plasma-migration` branch. Do not treat this branch or any development ISO as production-ready until the project owner completes real boot, installation, desktop, and hardware evaluation. GitHub Actions build and package the system; they do not perform runtime or hardware testing.

## Desktop architecture

- **Desktop environment:** KDE Plasma 6, using the Plasma X11 session as the compatibility baseline for older graphics hardware and current desktop widgets.
- **Display manager:** SDDM.
- **File manager:** Dolphin.
- **Terminal:** Konsole.
- **Window manager:** KWin, configured with compositing and heavy effects disabled by default.
- **Control Center:** Native Qt 6 Redro application with Overview, Applications, Desktop Widgets, searchable categorized System Settings, and Software Updates.
- **Appearance:** Breeze foundation, Redro charcoal/crimson identity, Papirus icons, and Redro regional wallpapers.
- **Widgets:** Conky-based clock, calendar, and system monitor, with separate windows and position persistence.
- **Welcome:** Native first-login Welcome screen with links to Control Center, installer, and Dolphin.
- **Authentication:** KDE Polkit agent; the live account requires password authentication for administrative actions.

## Live session credentials

- Username: `redro`
- Live-only password: `redro`
- The live user has administrative access through sudo and the wheel group.
- The password is only for the temporary live environment; it is not copied into an installed system.

## Regional wallpapers

First-login setup offers all 14 Syrian governorates and an outside-Syria Redro default. Ten governorates currently have dedicated photos; Rural Damascus, Idlib, Daraa, and As-Suwayda temporarily use the Redro default until their regional photos are added. The KDE wallpaper initializer must not overwrite a completed regional selection on later logins.

## Included applications

- Firefox
- GIMP
- VLC and MPV
- LibreOffice
- Thunderbird
- Evince
- Dolphin, Ark, and common archive tools
- Konsole, Spectacle, Htop, and Fastfetch
- Git, curl, and wget

The exact package set is defined in [the Archiso package list](iso/profile/packages.x86_64) and the Redro package dependencies.

## Software updates

The Control Center includes an initial Software Update Center. It uses `checkupdates` from `pacman-contrib` to list available updates from configured Arch repositories. The install action opens Konsole and runs `sudo pacman -Syu`, allowing pacman to show its transaction and request authentication.

This is an initial implementation, not yet equivalent to Linux Mint Update Manager. A complete in-app transaction preview, changelog/history, automatic refresh, signed production Redro repository, and rollback service remain planned.

The target principle is **install once, update in place**: routine system updates should not require downloading a new ISO. See [the update-system design](docs/UPDATE_SYSTEM.md).

## Installer and release readiness

The live desktop provides an Install Redro OS shortcut. The current installer launches Archinstall's interactive text interface; it is **not a graphical installer**. The wrapper performs Redro post-install setup after Archinstall returns, but the complete installation path still requires disposable-disk and physical-machine validation.

Do not treat the project as stable or ready for broad physical installation until the release gates in [Project Status](docs/PROJECT_STATUS.md) have been passed.

## Windows application compatibility

Wine and Bottles are planned as optional user-installed Windows-compatibility tools; neither is bundled in the default ISO. Other specialist applications remain the user's choice. See [the compatibility plan](docs/WINDOWS_APP_COMPATIBILITY.md).

## Development workflow

The project uses a living task list. **Before starting work, review [TODO.md](TODO.md); after every meaningful change, update it to reflect implemented work, new findings, blockers, and the next priority.** GitHub Actions are limited to builds and deployments; real runtime and hardware testing is performed by the project owner.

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
- [KDE desktop defaults](docs/KDE_DESKTOP_DEFAULTS.md)

## Website

- [Redro OS home](https://mhamedshasho.github.io/Redro-OS/)
- [User guide](https://mhamedshasho.github.io/Redro-OS/users/)
- [Developer portal](https://mhamedshasho.github.io/Redro-OS/developers/)
- [What's New](https://mhamedshasho.github.io/Redro-OS/updates/)
- [Wine compatibility](https://mhamedshasho.github.io/Redro-OS/wine/)
- [Project data](https://mhamedshasho.github.io/Redro-OS/data/)

## Design principles

1. Arch Linux foundation and native Linux system interfaces.
2. KDE Plasma is the only supported desktop environment.
3. Native Qt 6 Redro UI; no WebKit runtime in the production desktop.
4. Keep optional compatibility features such as Wine installable on demand.
5. Keep privileged operations outside the unprivileged UI bridge and require authentication.
6. Prioritize session stability, recovery, hardware compatibility, accessibility, and measured performance.
7. Keep updates transparent, signed, reviewable, and independent from ISO downloads.

## Target platform

- Architecture: x86_64.
- Desktop: KDE Plasma 6 with an X11 compatibility baseline.
- Low-memory operation is a design goal, not a verified compatibility guarantee.
- No minimum RAM or GPU claim is published until measured.

## License

License selection will be made before the first public stable release.
