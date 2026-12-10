# Redro OS

A lightweight Arch Linux-based desktop distribution with a custom Redro interface.

## Project goals

- Support older and modern x86_64 PCs.
- Keep the base system minimal and avoid unnecessary background services.
- Provide a custom HTML/CSS/JavaScript desktop experience hosted by a native Linux application.
- Keep native Linux applications available.
- Work offline wherever practical.
- Offer a simplified low-memory mode, subject to hardware testing.

## Current status

**Stage: Desktop prototype with source-integrated native bridge**

The repository contains a browser-based UI prototype, a GTK4/WebKitGTK 6.0 native host, a Rust request validator linked through a C ABI, an asynchronous WebKit message transport, and a native desktop-application catalog. The host validates requests before handling status, application listing, and desktop-ID-based application launching. Requests are rate-limited and duplicate IDs are rejected.

The native application catalog and Rust-validated system bridge are connected to the GTK/WebKitGTK host source. An Arch Linux PKGBUILD and package workflow successfully produced an x86_64 package artifact containing the host, desktop shell, and launcher entry. Runtime behavior and application launching still need verification on an actual Arch Linux desktop session. An initial Archiso live profile and CI workflow are now in place; the first ISO build is being validated. The live image is an evaluation environment, not an installer.

The public browser preview is available at [mhamedshasho.github.io/Redro-OS](https://mhamedshasho.github.io/Redro-OS/). It includes Arabic/English RTL support, responsive window management, local appearance profiles, selectable Redro wallpapers, custom wallpaper upload, and the current Redro emblem branding.

## Design principles

1. Arch Linux as the system foundation.
2. Explicit separation between the desktop UI and privileged system services.
3. No always-running AI service.
4. Lazy-load optional applications and features.
5. Prefer a shared WebKitGTK host over Electron processes per application, subject to compatibility and memory testing.
6. Measure memory use on real hardware before publishing performance claims.
7. Never expose arbitrary shell execution or unrestricted filesystem access to the web UI.

## Current milestones

- [x] Record the system architecture and security boundaries.
- [x] Build the first HTML/CSS/JavaScript desktop prototype.
- [x] Add Arabic/English RTL support and responsive window management.
- [x] Add local appearance profiles, wallpaper presets, and custom branding.
- [x] Define a provisional GTK/WebKitGTK runtime direction.
- [x] Define the version 0.1 system-bridge contract.
- [x] Add the initial GTK4/WebKitGTK host source scaffold.
- [x] Add a development-stage local shell navigation boundary.
- [x] Add a native catalog for visible desktop entries and ID-based launching.
- [x] Add an Arch Linux package recipe and CI build workflow.
- [x] Produce the x86_64 Arch package artifact in CI.
- [ ] Install and run the native host on an actual Arch Linux desktop session.
- [x] Connect the Rust validator to a WebKitGTK message handler.
- [x] Expose the catalog through the validated bridge.
- [ ] Test application discovery and launching on a clean Arch Linux user session.
- [ ] Build and validate the first Archiso live image.
- [ ] Test boot, installation, hardware support, and memory use.

See [the architecture document](docs/ARCHITECTURE.md), [the roadmap](docs/ROADMAP.md), [the runtime decision](docs/decisions/0001-desktop-rendering-runtime.md), [the system bridge contract](docs/SYSTEM_BRIDGE.md), and [native-host security notes](docs/NATIVE_HOST_SECURITY.md).

## Target platform

- Architecture: x86_64
- Firmware: UEFI first; legacy BIOS support to be evaluated
- Memory: low-memory operation is a design goal, not yet a verified compatibility guarantee
- Filesystem: ext4 initially
- Initial desktop direction: GTK + WebKitGTK host; X11 prototype session

## License

License selection will be made before the first public release.
