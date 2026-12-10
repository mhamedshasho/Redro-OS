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
- [x] Add named local theme profiles.
- [x] Extract appearance, window geometry, workspace, and launcher logic into dedicated modules.
- [x] Add keyboard shortcuts and reduced-motion handling.
- [ ] Validate multi-window and workspace behavior in a real browser at desktop and mobile sizes.
- [x] Document manual prototype tests.
- [ ] Verify layout at low resolutions and with keyboard-only navigation.

## Phase 2 — Native host and integration
- [x] Define the version 0.1 system bridge contract.
- [x] Add the initial GTK4/WebKitGTK 6.0 host source and CMake build definition.
- [x] Load the prototype shell from a local file URI in the initial host skeleton.
- [x] Add a development-stage local shell resource navigation boundary.
- [x] Add a GLib GAppInfo desktop-entry catalog module.
- [x] Resolve application launches only by validated desktop-entry identifier.
- [x] Add a pinned Arch Linux PKGBUILD and package CI workflow.
- [x] Build the x86_64 Arch package artifact in CI.
- [ ] Install and run the host and catalog on an actual Arch Linux desktop.
- [x] Connect the Rust validator to the GTK/WebKitGTK host message handler.
- [x] Prepare the desktop launcher to render native application catalog results and dispatch desktop-ID launch requests.
- [x] Expose catalog listing and launching through the validated bridge.
- [x] Add request de-duplication, rate limiting, and origin checks at the bridge boundary.
- [ ] Add scoped file operations only after a separate security review.
- [ ] Add network status and settings integration.
- [ ] Add notifications and session controls.
- [x] Add compressed zram swap with an adaptive memory-based size and high swap priority.
- [ ] Validate zram compression, CPU overhead, and memory pressure on 2 GB and 4 GB hardware.
- [ ] Add optional Windows application compatibility guidance and per-app Wine prefix management.

## Phase 3 — Live system
- [x] Add the initial Archiso profile and CI build workflow.
- [x] Produce and upload the first bootable x86_64 live ISO in CI.
- [ ] Boot-test in a virtual machine.
- [ ] Test UEFI boot.
- [ ] Test legacy BIOS if feasible.
- [ ] Validate Wi-Fi, audio, graphics, and storage detection.
- [ ] Verify native app discovery and launching in the live session.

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
