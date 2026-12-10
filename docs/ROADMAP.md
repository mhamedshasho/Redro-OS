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
- [x] Add the GTK4/WebKitGTK host and native desktop application catalog.
- [x] Add the pinned Arch package recipe and package CI workflow.
- [x] Connect the Rust validator to the native WebKit message handler.
- [x] Expose catalog listing and launching through the validated bridge.
- [x] Add request de-duplication, rate limiting, and origin checks.
- [x] Add compressed zram swap with adaptive memory-based size.
- [ ] Install and run the host on an actual Arch Linux desktop.
- [ ] Add scoped file operations only after security review.
- [ ] Add network status, notifications, and session controls.
- [ ] Validate zram on 2 GB and 4 GB hardware; record VM memory measurements using [the VM test plan](VM_TEST_PLAN.md).
- [ ] Add optional Wine prefix management.

## Phase 3 — Live system
- [x] Add the initial Archiso profile and CI build workflow.
- [x] Produce the first x86_64 live ISO in CI.
- [x] Configure automatic unprivileged `redro` live-session account creation and autologin.
- [x] Build the experimental live ISO in CI (run [#70](https://github.com/mhamedshasho/Redro-OS/actions/runs/48640818056)); this confirms image creation only, not runtime boot.
- [ ] Validate BIOS and UEFI El Torito boot catalog entries in CI. Build #71 created the ISO but its validation script used the wrong xorriso column name; the check is corrected in commit `046bf715fd23819648942b567fe88b47f58652a5` and will be rerun.
- [ ] Boot-test in a virtual machine (follow [the VM test plan](VM_TEST_PLAN.md)).
- [ ] Test UEFI and legacy BIOS where feasible.
- [ ] Validate Wi-Fi, audio, graphics, storage, and application launching.

## Phase 4 — Installer
- [x] Review installer patterns from Archinstall, Calamares, and Fedora Anaconda; record Redro-specific decisions in [DISTRO_RESEARCH.md](DISTRO_RESEARCH.md).
- [x] Add a read-only hardware inventory helper to the live image.
- [ ] Verify Calamares package availability, dependencies, and module compatibility for the selected Arch repositories.
- [ ] Build and brand a minimal graphical installer configuration.
- [ ] Connect hardware inventory to repository-based driver and firmware selection.
- [ ] Decide partitioning defaults.
- [ ] Produce a clearly labeled install ISO for first-time installation and recovery.
- [ ] Add installation flow.
- [ ] Add bootloader configuration.
- [ ] Test install and first boot on clean virtual disks (follow [the VM test plan](VM_TEST_PLAN.md)).

## Phase 5 — In-place updates and editions
- [x] Define the install-once/update-in-place policy.
- [x] Document package-based updates and desktop-edition architecture.
- [ ] Define signed release metadata format and changelog generation for every Redro release.
- [ ] Design updater entries with version/date/type and a visible **What's included in this update** list directly underneath.
- [ ] Implement graphical update checking, changelog display, and transaction summaries.
- [ ] Add installed-update history / What's new view.
- [ ] Implement a narrowly scoped privileged package transaction service with polkit authorization.
- [ ] Verify package signatures and repository trust.
- [ ] Add download progress, logs, failure recovery, and reboot-required status.
- [ ] Add optional desktop edition groups, including LXQt, with dependency conflict checks.
- [ ] Define and test supported major-release upgrade paths.
- [ ] Keep ISO use limited to first installation, recovery, and exceptional migrations.

## Phase 6 — Hardware validation
- [ ] Test on a 2 GB RAM machine.
- [ ] Test on a 4 GB RAM machine.
- [ ] Test on a modern machine.
- [ ] Record idle and workload memory measurements.
- [ ] Fix regressions before release.

## Release rule
Every successful ISO build from the main branch is published automatically as a GitHub pre-release for traceability. Pull-request builds are not published. Do not label an image stable or publish performance claims until boot, installation, hardware, update, and memory tests have passed.
