# Redro OS

**Built in Syria.**

Redro OS is an Arch Linux-based desktop distribution project. Its current desktop direction is **XFCE with a native Qt 6 Redro Control Center** and a small Rust bridge-core validator.

## Project status

**Development status: in progress — not a stable release.** ISO generation and publishing are intentionally paused until the native frontend, backend contracts, integration, security review, accessibility, and runtime validation gates are complete. The repository has an Archiso profile, but there is no currently approved production ISO or completed graphical installer.

The HTML/CSS/JavaScript desktop is a browser preview and design reference only. It is not the production desktop. XFCE is the actual desktop environment; Qt 6 is used for Redro's native control-center application. The Rust bridge-core currently validates bounded protocol v1 requests; it is not yet a running daemon and the frontend is not fully integrated end-to-end with it.

## Implemented foundations

- Arch Linux and Archiso configuration in the repository.
- XFCE and SDDM live-session configuration.
- Initial XFCE appearance, session, and Conky widget configuration.
- Native Qt 6 Control Center with Redro Dark/Light appearance, application categories and favorites, Arabic/English UI foundations, and compact navigation.
- Redro-owned Network and Sound pages for saved NetworkManager profiles, Wi-Fi radio, audio devices, volume and mute controls.
- Nemo integration with Redro-Papirus icon variants and first-login appearance defaults.
- Read-only system overview for CPU, memory, uptime, kernel, storage, battery, network, and audio where system interfaces exist.
- Rust bridge-core request validation and edge-case tests.
- Arabic locale detection for right-to-left layout direction.
- GitHub Actions workflows for native package and website checks.

These foundations still require runtime testing. A successful package build or unit test is not proof of correct operation on real hardware.

## Updates

The project follows the target principle **install once, update in place**. Routine updates should use signed package repositories, show a changelog and exact transaction preview, and never require downloading a new ISO. The native Control Center includes an Arabic/English system-update page using Arch's `checkupdates` and a confirmed `pacman -Syu` transaction. A dedicated signed Redro binary package repository, automated Redro package release pipeline, graphical transaction progress, installer, and recovery workflow are not implemented yet. See [the update-system design](docs/UPDATE_SYSTEM.md) and [the What's New page](https://mhamedshasho.github.io/Redro-OS/updates/).

## Windows application compatibility

The Archiso package selection includes Wine, Bottles, LibreOffice Fresh, Pinta, Aisleriot, GNOME Chess, GNOME Mines and SuperTuxKart. Availability depends on successful Arch repository resolution during ISO creation. See [the compatibility plan](docs/WINDOWS_APP_COMPATIBILITY.md).

## Website

- [Redro OS home](https://mhamedshasho.github.io/Redro-OS/)
- [User guide](https://mhamedshasho.github.io/Redro-OS/users/)
- [Developer portal](https://mhamedshasho.github.io/Redro-OS/developers/)
- [What's New](https://mhamedshasho.github.io/Redro-OS/updates/)
- [Wine compatibility](https://mhamedshasho.github.io/Redro-OS/wine/)
- [Project data](https://mhamedshasho.github.io/Redro-OS/data/)

## Technical references

- [Architecture](docs/ARCHITECTURE.md)
- [Linux package source support and security boundaries](docs/LINUX_PACKAGE_SUPPORT.md)
- [Signed repository operations and key custody](docs/SIGNED_REPOSITORY_OPERATIONS.md)
- [Project status](docs/PROJECT_STATUS.md)
- [Manual hardware validation checklist](docs/HARDWARE_TEST_CHECKLIST.md)
- [Roadmap](docs/ROADMAP.md)
- [Bridge API](docs/BRIDGE_API.md)
- [Redro Core integration guide for developers and industrial devices](docs/CORE_FOR_INTEGRATORS.md)
- [Known problems](docs/KNOWN_PROBLEMS.md)
- [Fixes log](docs/FIXES.md)
- [VM test plan](docs/VM_TEST_PLAN.md)

## Design principles

1. Arch Linux foundation and native Linux system interfaces.
2. XFCE remains the real desktop baseline.
3. Native Qt 6 Redro UI; no WebKit runtime in the production desktop.
4. Keep optional compatibility features such as Wine installable on demand.
5. Keep privileged operations outside the unprivileged UI bridge.
6. Measure memory use and hardware compatibility before publishing claims.
7. Keep updates transparent, signed, reviewable, and independent from ISO downloads.

## Target platform

- Architecture: x86_64.
- Desktop: XFCE / X11 baseline.
- Low-memory operation is a design goal, not a verified compatibility guarantee.
- No minimum RAM or GPU claim is published until measured.

## License

License selection will be made before the first public stable release.

### Linux application compatibility

Redro includes Flatpak support and FUSE2 for AppImage compatibility. The System Updates page checks configured Flatpak remotes, optional Snap installations, and AUR helpers when present, while clearly distinguishing these sources from official signed Arch repositories. Flathub is enabled only with user approval. Snap and AUR are optional; AppImage updates depend on each publisher. Redro does not claim that one package manager can securely update every Linux application format.
