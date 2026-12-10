# Redro OS

A lightweight Arch Linux-based desktop distribution with a custom Redro interface.

## Project goals

- Support older and modern x86_64 PCs.
- Keep the base system minimal and avoid unnecessary background services.
- Use adaptive zram swap to improve behavior under memory pressure.
- Provide a custom HTML/CSS/JavaScript desktop experience hosted by a native Linux application.
- Keep native Linux applications available.
- Work offline wherever practical.
- Offer a simplified low-memory mode, subject to hardware testing.

## Current status

**Stage: First bootable live ISO built; runtime validation pending**

The repository contains a browser-based UI prototype, a GTK4/WebKitGTK 6.0 native host, a Rust request validator linked through a C ABI, an asynchronous WebKit message transport, and a native desktop-application catalog. The host validates requests before handling status, application listing, and desktop-ID-based application launching. Requests are rate-limited and duplicate IDs are rejected.

The live profile and installed desktop package now include systemd zram-generator with a capped RAM-sized compressed swap device using LZ4. This is a memory-pressure safety net, not a substitute for physical RAM; its CPU and compression behavior still require testing on target hardware.

The native application catalog and Rust-validated system bridge are connected to the GTK/WebKitGTK host source. An Arch Linux PKGBUILD and package workflow successfully produced an x86_64 package artifact. The Archiso workflow has now successfully built and uploaded the first bootable x86_64 live ISO. The image starts an ephemeral root session and launches the Redro shell under Openbox. It is for evaluation only: it has no installer or persistent user setup. Successful CI image creation does not yet prove that the image boots correctly in a VM or on physical hardware.

[Open the successful live ISO workflow](https://github.com/mhamedshasho/Redro-OS/actions/runs/48564536365) and download the `redro-live-x86_64-iso` artifact from its Artifacts section. The artifact is approximately 1.14 GB and expires on 2027-03-10.

Runtime behavior, application launching, boot compatibility, and hardware support still need verification on actual systems. The live image is not a production release.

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
- [x] Build and upload the first x86_64 Archiso live image.
- [ ] Boot-test the ISO in a virtual machine (UEFI and BIOS).
- [ ] Test application discovery and launching on a clean Arch Linux user session.
- [ ] Test graphics, networking, audio, and storage on target hardware.
- [ ] Measure memory use on representative hardware.

See [the architecture document](docs/ARCHITECTURE.md), [the roadmap](docs/ROADMAP.md), [the runtime decision](docs/decisions/0001-desktop-rendering-runtime.md), [the system bridge contract](docs/SYSTEM_BRIDGE.md), [native-host security notes](docs/NATIVE_HOST_SECURITY.md), and [live ISO notes](iso/README.md).

## Target platform

- Architecture: x86_64
- Firmware: UEFI first; legacy BIOS support to be evaluated
- Memory: low-memory operation is a design goal, not yet a verified compatibility guarantee
- Filesystem: ext4 initially
- Initial desktop direction: GTK + WebKitGTK host; X11 prototype session

## License

License selection will be made before the first public release.
