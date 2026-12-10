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

**Stage: Desktop prototype and native-host scaffold**

The repository contains a browser-based UI prototype, architecture documents, a GTK4/WebKitGTK 6.0 native-host source scaffold, an isolated Rust bridge validator, and a constrained system-bridge contract. The browser prototype is not connected to Linux system services.

The native host source has a development-stage navigation boundary that limits local navigation to the desktop shell resource directory. It has not yet been compiled or security-tested on Arch Linux. There is no connected native bridge, application launcher integration, installer, or bootable ISO.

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
- [x] Add Arabic/English interface direction and theme switching to the prototype.
- [x] Add responsive window management, workspaces, launcher search, and dock task switching.
- [x] Add persistent wallpaper presets, custom wallpaper upload, and local theme profiles.
- [x] Define a provisional native rendering-runtime direction.
- [x] Define the version 0.1 system-bridge contract.
- [x] Add the initial GTK4/WebKitGTK host source scaffold.
- [x] Restrict development-host navigation to local shell resources.
- [ ] Compile and run the native host on Arch Linux.
- [ ] Connect and test the validated native message bridge.
- [ ] Implement and test allowlisted application discovery and launching.
- [ ] Create an Archiso live image.
- [ ] Test boot, installation, hardware support, and memory use.
- [ ] Publish reproducible ISO build instructions.

See [the architecture document](docs/ARCHITECTURE.md), [the roadmap](docs/ROADMAP.md), [the runtime decision](docs/decisions/0001-desktop-rendering-runtime.md), [the system bridge contract](docs/SYSTEM_BRIDGE.md), and [native-host security notes](docs/NATIVE_HOST_SECURITY.md).

## Target platform

- Architecture: x86_64
- Firmware: UEFI first; legacy BIOS support to be evaluated
- Memory: low-memory operation is a design goal, not yet a verified compatibility guarantee
- Filesystem: ext4 initially
- Initial desktop direction: GTK + WebKitGTK host; X11 prototype session

## License

License selection will be made before the first public release.
