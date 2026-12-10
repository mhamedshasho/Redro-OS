# Redro OS

A lightweight Arch Linux-based desktop distribution with a custom Redro interface.

## Project goals

- Support older and modern x86_64 PCs.
- Keep the base system minimal and avoid unnecessary background services.
- Provide a custom HTML/CSS/JavaScript desktop experience.
- Keep native Linux applications available.
- Work offline wherever practical.
- Offer a simplified low-memory mode, subject to hardware testing.

## Current status

**Stage: Foundation**

This repository currently contains project architecture and development plans. It is not yet a bootable ISO or an installable operating system.

## Design principles

1. Arch Linux as the system foundation.
2. Explicit separation between the desktop UI and privileged system services.
3. No always-running AI service.
4. Lazy-load optional applications and features.
5. Prefer native packages over Electron applications.
6. Measure memory use on real hardware before publishing performance claims.

## Planned milestones

- [ ] Define the minimal base system and boot strategy.
- [ ] Build the Redro desktop shell prototype.
- [ ] Implement a permission-controlled system bridge.
- [ ] Add file management, settings, and application launching.
- [ ] Create an Archiso-based installer image.
- [ ] Test boot, installation, hardware support, and memory use.
- [ ] Publish reproducible ISO build instructions.

See [the architecture document](docs/ARCHITECTURE.md) and [the roadmap](docs/ROADMAP.md).

## Target platform

- Architecture: x86_64
- Firmware: UEFI first; legacy BIOS support to be evaluated
- Memory: low-memory operation is a design goal, not yet a verified compatibility guarantee
- Filesystem: ext4 initially

## License

License selection will be made before the first public release.
