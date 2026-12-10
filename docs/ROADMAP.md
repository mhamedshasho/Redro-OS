# Redro OS Roadmap

## Phase 0 — Foundation
- [x] Create repository.
- [x] Record architecture and constraints.
- [ ] Choose and document the initial display stack.
- [ ] Define supported hardware test matrix.

## Phase 1 — Desktop prototype
- [ ] Create responsive Redro desktop UI.
- [ ] Add launcher and application grid.
- [ ] Add desktop settings mockup.
- [ ] Add keyboard navigation and accessibility.
- [ ] Verify layout at low resolutions.

## Phase 2 — Native integration
- [ ] Define the system bridge API.
- [ ] Implement safe application launching.
- [ ] Implement scoped file operations.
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
