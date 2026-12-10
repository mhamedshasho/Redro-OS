# Redro OS

**Built in Syria.**

A Syrian Linux desktop project built on Arch Linux foundations, with a custom Redro interface and Arabic-first design goals.

## Project goals
- Support older and modern x86_64 PCs.
- Keep the base system minimal and avoid unnecessary background services.
- Use adaptive zram swap to improve behavior under memory pressure.
- Provide a custom HTML/CSS/JavaScript desktop hosted by a native Linux application.
- Keep native Linux applications available and work offline wherever practical.
- Install once and receive normal system updates without repeatedly downloading installation images.

## Current status
**Stage: First bootable live ISO built; runtime validation pending**

The repository contains a browser-based UI prototype, a GTK4/WebKitGTK 6.0 native host, a Rust request validator linked through a C ABI, an asynchronous WebKit message transport, and a native desktop-application catalog. The host validates requests before handling status, application listing, and desktop-ID-based application launching. Requests are rate-limited and duplicate IDs are rejected.

The live profile and installed desktop package include systemd zram-generator with a capped RAM-sized compressed swap device using LZ4. This is a memory-pressure safety net, not a substitute for physical RAM; its CPU and compression behavior still require testing on target hardware.

The Archiso workflow builds and uploads an x86_64 live ISO. The live profile creates an ephemeral, unprivileged `redro` account and launches the Redro shell under Openbox. It is for evaluation only: it has no installer or persistent user setup. A BIOS QEMU test of the earlier image reached initramfs but failed during `initrd-switch-root`; the profile now includes the Archiso mkinitcpio hook configuration and CI checks it. The corrected profile still needs a fresh ISO build and a successful VM boot before the boot gate can pass.

Runtime behavior, application launching, boot compatibility, and hardware support still need verification in VMs and on actual systems. The live image is not a production release. Virtual-machine testing is the primary validation gate; see [the VM test plan](docs/VM_TEST_PLAN.md).

The public browser preview is available at [mhamedshasho.github.io/Redro-OS](https://mhamedshasho.github.io/Redro-OS/). It includes Arabic/English RTL support, responsive window management, local appearance profiles, selectable Redro wallpapers, custom wallpaper upload, and Redro branding.

## Update policy

Redro OS is designed around **install once, update in place**:
- The ISO is for initial installation, fresh installations, and recovery media.
- Routine system and application updates use signed repository packages. They must not download or reinstall the ISO.
- Updates fetch only package archives and metadata required for the selected transaction.
- Desktop editions such as LXQt are optional package groups installable from a graphical edition manager; changing the desktop must not require a new ISO.
- Major release transitions use a documented package upgrade path when safe. A fresh ISO is a recovery or exceptional migration option, not the normal update mechanism.
- The graphical updater shows what will change, obtains approval, reports failures, and offers a safe reboot action when required.

The graphical updater and privileged transaction service are planned work, not implemented yet. See [the update-system design](docs/UPDATE_SYSTEM.md).

## Design principles
1. Arch Linux as the system foundation.
2. Explicit separation between the desktop UI and privileged system services.
3. No always-running AI service.
4. Lazy-load optional applications and features.
5. Prefer a shared WebKitGTK host over Electron processes per application, subject to compatibility and memory testing.
6. Measure memory use on real hardware before publishing performance claims.
7. Never expose arbitrary shell execution or unrestricted filesystem access to the web UI.
8. Never make routine updates depend on downloading a full ISO.

## Current milestones
- [x] Record the system architecture and security boundaries.
- [x] Build the first HTML/CSS/JavaScript desktop prototype.
- [x] Add Arabic/English RTL support and responsive window management.
- [x] Add local appearance profiles, wallpaper presets, and custom branding.
- [x] Define a provisional GTK/WebKitGTK runtime direction.
- [x] Define the version 0.1 system-bridge contract.
- [x] Add the initial GTK4/WebKitGTK host source scaffold.
- [x] Add a native catalog for visible desktop entries and ID-based launching.
- [x] Add an Arch Linux package recipe and CI build workflow.
- [x] Connect the Rust validator to a WebKitGTK message handler.
- [x] Expose the catalog through the validated bridge.
- [x] Build and upload the first x86_64 Archiso live image.
- [ ] Boot-test the ISO in a virtual machine (UEFI and BIOS).
- [ ] Test application discovery and launching on a clean Arch Linux user session.
- [ ] Test graphics, networking, audio, and storage on target hardware.
- [ ] Measure memory use on representative hardware.
- [ ] Implement the graphical in-place updater and safe privileged transaction service.
- [ ] Implement optional desktop-edition management, including LXQt, without reinstalling.
- [ ] Validate supported major-release upgrade and recovery paths.

See [the VM test plan](docs/VM_TEST_PLAN.md), [the architecture document](docs/ARCHITECTURE.md), [the roadmap](docs/ROADMAP.md), [the system bridge contract](docs/SYSTEM_BRIDGE.md), [native-host security notes](docs/NATIVE_HOST_SECURITY.md), and [live ISO notes](iso/README.md).

## Target platform
- Architecture: x86_64
- Firmware: UEFI first; legacy BIOS support to be evaluated
- Memory: low-memory operation is a design goal, not yet a verified compatibility guarantee
- Filesystem: ext4 initially
- Initial desktop direction: GTK + WebKitGTK host; X11 prototype session

## License
License selection will be made before the first public release.
