# Redro OS Roadmap

## Phase 0 — Foundation
- [x] Create repository.
- [x] Record architecture and constraints.
- [x] Select a provisional GTK/WebKitGTK desktop-host direction.
- [ ] Validate the selected runtime against current Arch packages and target hardware.
- [ ] Define supported hardware test matrix.

## Phase 1 — Desktop prototype
- [x] Create responsive Redro desktop UI.
- [x] Add launcher and application previews.
- [x] Add desktop language and appearance controls.
- [x] Add locally saved wallpaper, logo, accent color presets, and desktop icon scaling.
- [x] Add named local theme profiles with save, apply, overwrite, and delete actions.
- [x] Extract appearance persistence and theme-profile operations into a dedicated JavaScript module.
- [x] Extract window drag, resize, and maximize behavior into a dedicated geometry module.
- [x] Extract workspace switching and visibility management into a dedicated JavaScript module.
- [x] Add keyboard shortcuts and reduced-motion handling.
- [x] Add a two-workspace prototype with per-window placement and taskbar switching.
- [ ] Validate multi-window and workspace behavior in a real browser at desktop and mobile sizes.
- [x] Document manual prototype tests.
- [ ] Verify layout at low resolutions and with keyboard-only navigation.

## Phase 2 — Native host and integration
- [x] Define the version 0.1 system bridge contract.
- [x] Add the initial GTK4/WebKitGTK 6.0 host source and CMake build definition.
- [x] Load the prototype shell from a local file URI in the initial host skeleton.
- [x] Add a development-stage local shell resource navigation boundary.
- [ ] Package the shell in a fixed read-only data directory and validate symlink/path behavior.
- [ ] Compile and run the host on Arch Linux; resolve API/version issues.
- [x] Implement isolated Rust bridge request validator for protocol v1.
- [ ] Run Rust unit tests and review validation behavior on a Linux build host.
- [ ] Connect the validator to the GTK/WebKitGTK host message handler.
- [ ] Implement allowlisted desktop-entry application discovery and launching.
- [ ] Add scoped file operations only after a separate security review.
- [ ] Add network status and settings integration.
- [ ] Add notifications and session controls.

## Phase 3 — Live system
- [ ] Create reproducible Archiso profile.
- [ ] Boot-test in a virtual machine.
- [ ] Test UEFI boot.
- [ ] Test legacy BIOS if feasible.
- [ ] Validate Wi-Fi, audio, graphics, and storage detection.

## Phase 4 — Installer
- [ ] Decide partitioning defaults.
- [ ] Add installation flow.
- [ ] Add bootloader configuration.
- [ ] Test install and first boot on clean virtual disks.

## Phase 5 — Hardware validation
- [ ] Test on a 2 GB RAM machine.
- [ ] Test on a 4 GB RAM machine.
- [ ] Test on a modern machine.
- [ ] Record idle and workload memory measurements.
- [ ] Fix regressions before release.

## Release rule

Do not label an image stable or publish performance claims until boot, installation, hardware, and memory tests have passed.
