# Redro OS

**Built in Syria.**

Redro OS is an Arch Linux-based desktop distribution project. Its current desktop direction is **XFCE with a native Qt 6 Redro Control Center** and a small Rust bridge-core validator.

## Project status

**Development status: in progress — not a stable release.** Production ISO publishing remains paused. An opt-in testing ISO workflow is available on the `work/iso-testing-readiness` branch; it produces a temporary Actions artifact only and does not publish a release. The workflow must complete and the image must pass VM tests before any hardware testing. The repository has an Archiso profile, but no completed graphical installer.

The HTML/CSS/JavaScript desktop is a browser preview and design reference only. It is not the production desktop. XFCE is the actual desktop environment; Qt 6 is used for Redro's native control-center application. The Rust bridge-core currently validates bounded protocol v1 requests; it is not yet a running daemon and the frontend is not fully integrated end-to-end with it.

## Implemented foundations

- Arch Linux and Archiso configuration in the repository.
- XFCE live-session configuration with tty1 autologin and `startx`.
- Nemo as the default directory handler and Papirus-Dark as the staged icon theme for the testing image.
- Initial XFCE appearance, session, and Conky widget configuration.
- Native Qt 6 control-center foundation and application discovery/launch support.
- Read-only system overview for CPU, memory, uptime, kernel, storage, battery, network, and audio where system interfaces exist.
- Rust bridge-core request validation and edge-case tests.
- Arabic locale detection for right-to-left layout direction.
- GitHub Actions workflows for native package and website checks.

These foundations still require runtime testing. A successful package build or unit test is not proof of correct operation on real hardware.

## Updates

The project follows the target principle **install once, update in place**. Routine updates should use signed package repositories, show a changelog and exact transaction preview, and never require downloading a new ISO. The graphical updater, privileged package service, signed Redro repository pipeline, installer, and recovery workflow are not implemented yet. See the [ISO testing guide](docs/ISO_TESTING_GUIDE.md) for the opt-in build and VM process. See [the update-system design](docs/UPDATE_SYSTEM.md) and [the What's New page](https://mhamedshasho.github.io/Redro-OS/updates/).

## Windows application compatibility

Wine support is a planned optional compatibility layer, not a feature currently included in the ISO package list. The Archiso pacman configuration includes multilib, but Wine, Winetricks, and Bottles are not included in the current package list. See [the compatibility plan](docs/WINDOWS_APP_COMPATIBILITY.md).

## Website

- [Redro OS home](https://mhamedshasho.github.io/Redro-OS/)
- [User guide](https://mhamedshasho.github.io/Redro-OS/users/)
- [Developer portal](https://mhamedshasho.github.io/Redro-OS/developers/)
- [What's New](https://mhamedshasho.github.io/Redro-OS/updates/)
- [Wine compatibility](https://mhamedshasho.github.io/Redro-OS/wine/)
- [Project data](https://mhamedshasho.github.io/Redro-OS/data/)

## Technical references

- [Architecture](docs/ARCHITECTURE.md)
- [Project status](docs/PROJECT_STATUS.md)
- [Roadmap](docs/ROADMAP.md)
- [Bridge API](docs/BRIDGE_API.md)
- [Redro Core integration guide for developers and industrial devices](docs/CORE_FOR_INTEGRATORS.md)
- [Known problems](docs/KNOWN_PROBLEMS.md)
- [Fixes log](docs/FIXES.md)
- [VM test plan](docs/VM_TEST_PLAN.md)
- [Release acceptance matrix](docs/RELEASE_ACCEPTANCE_MATRIX.md)
- [ISO testing guide](docs/ISO_TESTING_GUIDE.md)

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
