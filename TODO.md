# Redro OS — Living TODO

Last reviewed: 2026-12-11  
Default branch: `main`

This is the project's active work queue and source of truth for the next engineering tasks.

## Working rules

1. Read this file before starting a task.
2. Work on the highest-priority unblocked item first unless the project owner changes the priority.
3. Inspect the current repository and runtime behavior before changing code; do not assume a feature is present or correct.
4. After every meaningful change, update this file in the same work session: mark verified work, record test evidence, add newly discovered issues, and identify the next task.
5. Never mark runtime, installation, hardware, or recovery acceptance complete based only on compilation, static checks, or an ISO build.
6. Do not call an ISO stable or recommend broad physical installation while Critical release gates remain open.
7. Preserve user data and the ability to recover the desktop during updates, display changes, and failures.

## Package CI source-ref review

- [x] Corrected the package recipe and workflow so feature-branch CI builds the exact triggering branch instead of silently cloning main.
- [ ] Verify package CI from this branch and a pull request; the source-ref correction is not accepted until the workflow run passes.

## Branch consolidation notes

- Reviewed all seven non-main branches and the three open pull requests against the current main tree.
- The current main already contains the core Welcome, Nemo, XFCE panel, display initialization, widgets, and manual desktop-recovery foundations; older branch copies are not safe to merge wholesale because they are divergent and include superseded workflow changes.
- Added a release acceptance matrix, hardware compatibility guide, runtime QA checklist, live test report template, signed repository operations design, and XFCE defaults guide from useful branch work, updated to match current main and clearly mark unverified behavior.
- These are documentation additions only; no runtime, hardware, installer, update-recovery, or boot-repair test is claimed.

## Current implementation snapshot

- [x] XFCE/X11 is the real desktop baseline; Nemo is the configured file manager.
- [x] Native Qt 6 Redro Control Center includes Overview, Applications, Desktop Widgets, Desktop Settings, and Software Updates.
- [x] Redro Dark/Light GTK themes, Papirus icon selection, XFWM defaults, and Redro wallpaper are configured.
- [x] Conky clock, calendar, and system monitor widgets have show/hide, position tracking, and configuration import support.
- [x] Native first-login Welcome screen has shortcuts to Control Center, installer, and file manager; it can be reopened from Applications.
- [x] Initial Software Update Center lists repository updates with `checkupdates`; installation invokes `sudo pacman -Syu` in a terminal.
- [x] Desktop application bundle includes Firefox, GIMP, VLC, LibreOffice, Thunderbird, MPV, Evince, archive tools, Htop, Fastfetch, Git, curl, and wget.
- [x] Live installer entry launches Archinstall's interactive text interface and runs a Redro post-install wrapper.
- [x] CI workflows exist for native desktop, Arch package, and ISO build/validation.
- [x] Added a manual XFCE desktop recovery helper and Applications-menu launcher; package and ISO workflow checks are updated.
- [x] Expanded the XFCE panel profile with Redro, Nemo, terminal, task list, workspace pager, tray, audio, clock, and session actions.
- [x] Added a static validator for panel plugins, launcher IDs, required packages, Conky autostart, and XFCE XML.
- [x] Made Control Center page content scrollable to prevent content clipping on shorter displays; runtime layout validation remains open.

These checkmarks describe source/configuration implementation. They do **not** mean all corresponding runtime behavior has passed acceptance testing.

## First-login regional wallpapers

- [x] Add the ten existing Syrian city/governorate photographs from `images/` to the installed Redro wallpaper directory through the Arch package.
- [x] Add first-login governorate selection to the Welcome setup; apply the matching regional image when available.
- [x] Add an explicit outside-Syria choice that applies the Redro default wallpaper.
- [ ] Add photographs for Idlib, Rural Damascus, Daraa, and As-Suwayda; those selections currently use the Redro default until matching images are added.
- [x] Build the Arch package and native Qt desktop on CI for commit `473da0ff80126ca27e40e54f1f72db63da668613`; both workflows passed. This confirms compilation/package creation only.
- [x] Add static CI validation for all wallpaper source files, package install mappings, governorate choices, and the outside-Syria default action.
- [ ] Build the ISO, then verify first-login selection, wallpaper persistence, and the outside-Syria option in a live VM.

## Critical — release blockers

### C1. Desktop crash and session recovery
- [x] Inspect the Control Center launch path and confirm it is a separate desktop process, not the XFCE session manager.
- [x] Add a manual recovery entry to restart XFCE panel/window manager/desktop components without intentionally logging out.
- [x] Add shell syntax and package-content checks for the recovery helper.
- [ ] Reproduce and investigate actual desktop/control-center crashes in a live session.
- [ ] Verify a crashed Control Center can be reopened without logging out.
- [ ] Verify panel, window-manager, and desktop recovery on a live session.
- [ ] Confirm application crashes do not terminate the user session or lose unrelated work.
- Acceptance: repeatedly trigger/reopen affected components in a live session; user session remains active and files remain intact.

### C2. Update failure and recovery
- [ ] Test interrupted and failed pacman transactions in a disposable VM.
- [ ] Add clear preflight checks for network, disk space, package database locks, and repository availability.
- [ ] Document safe recovery steps for interrupted package transactions.
- [ ] Design a Redro update workflow with transaction visibility and recovery safeguards.
- Acceptance: a failed update is reported clearly, the system remains bootable, and documented recovery succeeds in a disposable test.

### C3. Boot failure and repair path
- [ ] Verify BIOS and UEFI boot on test VMs.
- [ ] Document a boot-repair path accessible from the installation/live medium.
- [ ] Verify recovery instructions for a broken bootloader and failed system update.
- Acceptance: intentionally test recoverable boot problems in a disposable VM and restore a bootable system.

### C4. Installer and installed-system validation
- [ ] Run Archinstall end-to-end against a disposable virtual disk.
- [ ] Verify the Redro post-install wrapper, package installation, services, user defaults, and bootloader integration.
- [ ] Boot the installed system from disk and verify first-login Welcome.
- [ ] Record any manual steps and failure cases; do not describe the current TUI installer as graphical.
- Acceptance: clean install, reboot, login, and core desktop smoke test all pass on a disposable disk.

## High — desktop usability and hardware

### H0. Panel and Control Center layout
- [ ] Verify the expanded panel layout in a live XFCE session at 1024×768 and 1366×768.
- [ ] Confirm every panel launcher and plugin loads without missing-plugin warnings.
- [ ] Verify Control Center pages scroll and remain reachable at 360×480, 768×600, and desktop sizes.

### H1. GPU and display compatibility
- [ ] Test the live desktop with available Intel, AMD, and NVIDIA configurations where practical.
- [ ] Verify fallback behavior when accelerated graphics are unavailable.
- [ ] Fix default resolution selection and scaling behavior.
- [ ] Verify display hot-plug and monitor switching do not leave windows or panels inaccessible.
- Acceptance: supported test configurations reach a usable desktop; display switching preserves access to the interface.

### H2. File manager
- [ ] Verify Nemo is the actual default for desktop folders, open-file actions, and launcher shortcuts.
- [ ] Test common file operations, removable drives, archives, and Arabic filenames.
- [ ] Remove or correct conflicting file-manager defaults.
- Acceptance: Nemo opens consistently and basic file operations work in a live and installed session.

### H3. Network
- [ ] Verify NetworkManager starts automatically in live and installed sessions.
- [ ] Test wired and Wi-Fi connection, reconnect, and suspend/resume where supported.
- [ ] Ensure network state is reflected correctly in Control Center.
- Acceptance: network connects and recovers after temporary disconnection without destabilizing the session.

### H4. Audio
- [ ] Verify PipeWire/WirePlumber or the selected audio stack starts correctly.
- [ ] Test output device selection, volume changes, mute, and reconnect.
- [ ] Ensure Control Center reflects the actual default output.
- Acceptance: audio output works and can be changed without restarting the desktop.

## Medium — polish and accessibility

### M1. Widgets
- [ ] Verify widgets can be dragged and remain at their chosen positions after logout/login.
- [ ] Fix any widget position reset or snap-back behavior.
- [ ] Verify imported widget configuration is validated and malformed files cannot break desktop startup.
- [ ] Improve widget add/remove and visibility controls.
- Acceptance: widget operations are reversible and do not crash or block XFCE.

### M2. Arabic and RTL
- [ ] Audit Control Center pages for RTL layout, alignment, icons, and mixed Arabic/English text.
- [ ] Verify Arabic filenames, menus, Welcome, and installer guidance.
- [ ] Test both Arabic and English locales.
- Acceptance: essential workflows remain readable and usable in both locales.

### M3. Performance
- [ ] Measure idle RAM, CPU, startup time, and disk footprint on a documented test machine.
- [ ] Identify unnecessary autostart services and widgets.
- [ ] Measure Control Center launch and page-refresh responsiveness.
- Acceptance: publish measured results and avoid unsupported minimum-hardware claims.

## Software Update Center — next iterations

- [ ] Move update listing, status, and errors fully into the native UI with robust timeout handling.
- [ ] Add an in-app transaction preview before package installation.
- [ ] Add update history and useful package/changelog details where reliable data is available.
- [ ] Add safe handling for privilege escalation and cancellation.
- [ ] Design and publish a signed Redro package repository before promising independent Redro app updates.
- [ ] Design a tested rollback/recovery strategy; do not claim rollback support before implementation and tests.

## Website, documentation, and release process

- [ ] Keep README, TODO, Project Status, Roadmap, Known Problems, and website claims synchronized.
- [ ] Record every test with commit SHA, workflow/run link, test environment, and result.
- [ ] Publish ISO checksum and build metadata only for the exact artifact being distributed.
- [ ] Define licensing before the first stable public release.
- [ ] Keep release status explicitly marked as development until all Critical gates pass.

## Test evidence log

| Date | Commit / run | Environment | Result |
|---|---|---|---|
| 2026-12-11 | Source commits through recovery helper | Repository inspection | Control Center launch path and XFCE recovery commands inspected; no live-session reproduction performed. |
| 2026-12-11 | Pending CI for recovery integration | GitHub Actions | Workflow updated to syntax-check helper and inspect packaged recovery files; result not yet available. |
| 2026-12-11 | `473da0ff80126ca27e40e54f1f72db63da668613` — [native build](https://github.com/mhamedshasho/Redro-OS/actions/runs/48863646148), [package build](https://github.com/mhamedshasho/Redro-OS/actions/runs/48863646060) | GitHub Actions / Ubuntu 24.04 + Arch container | Native Qt build and Arch package build passed; package artifact uploaded. No live XFCE or ISO test. |
| 2026-12-11 | Package artifact `redro-os-0.1.0-12-x86_64.pkg.tar.zst` from run `48863646060` | Package archive inspection | Confirmed all ten Syrian PNG wallpapers plus the Redro SVG are installed under `/usr/share/backgrounds/redro/`; confirmed the first-login Welcome autostart entry is packaged. |
| — | — | Physical hardware | Not yet recorded. |
| — | — | Disposable-disk installation | Not yet recorded. |

## Next task

**Continue C1 with a live-session test harness and non-destructive crash/restart verification.** Confirm the helper's commands against the XFCE versions in the Arch build environment, then test Control Center exit/relaunch and panel/window-manager recovery in a disposable live VM. Do not claim C1 accepted until that runtime evidence exists.


## Cinnamon-inspired desktop shell

- [x] Use the repository's `images/logo for start.png` as the XFCE Whisker start-menu button icon.
- [x] Replace the basic applications menu with the searchable Whisker menu and include it in both ISO and package dependencies.
- [x] Expand the bottom panel to 48 px, add Firefox to pinned launchers, group task buttons, and configure a compact digital clock/date.
- [x] Add static validation for the start logo, menu plugin, launchers, and panel dimensions.
- [ ] Build and boot the updated ISO to tune menu sizing, panel spacing, window-button grouping, and theme consistency against Linux Mint Cinnamon.
- [ ] Add a matching Redro XFWM window-decoration theme and refine desktop context-menu behavior after visual testing.
