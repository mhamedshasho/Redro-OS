# Redro OS — Living TODO

Last reviewed: 2026-12-11  
Default branch: `main`

This is the project's active work queue and source of truth for the next engineering tasks.

## Working rules

1. Read this file before starting a task.
2. Work on the highest-priority unblocked item first unless the project owner changes the priority.
3. Inspect the current repository and runtime behavior before changing code; do not assume a feature is present or correct.
4. After every meaningful change, update this file in the same work session: record implemented work, source/build evidence when available, user-owned runtime test notes when supplied, newly discovered issues, and the next task.
5. Never mark runtime, installation, hardware, or recovery acceptance complete based only on compilation, static checks, or an ISO build.
6. Do not call an ISO stable or recommend broad physical installation while Critical release gates remain open.
7. Preserve user data and the ability to recover the desktop during updates, display changes, and failures.

## GitHub Actions policy

- [x] Removed automated test, VM boot, installer-audit, and prototype-check workflows at the project owner's request.
- [x] Removed test steps from the native desktop workflow; it now builds the Qt desktop application only.
- [x] Removed website validation commands from the Pages deployment workflow; it now syncs and deploys website files.
- [x] Removed the ISO workflow while ISO generation remains paused by the architecture and roadmap policy.
- [ ] Keep GitHub Actions limited to useful build/package/deployment work; all real boot, install, desktop, and hardware testing is performed by the project owner.

## Package build workflow

- [x] Corrected the package recipe and workflow so a build uses the triggering branch instead of silently cloning main.
- [ ] Keep package workflow focused on producing the Arch package artifact; no test job is required.

## Branch consolidation notes

- Reviewed all seven non-main branches and the three open pull requests against the current main tree.
- The current main already contains the core Welcome, Nemo, XFCE panel, display initialization, widgets, and manual desktop-recovery foundations; older branch copies are not safe to merge wholesale because they are divergent and include superseded workflow changes.
- Added a release acceptance matrix, hardware compatibility guide, runtime QA checklist, live test report template, signed repository operations design, and XFCE defaults guide from useful branch work, updated to match current main and clearly mark unverified behavior.
- These are documentation additions only; no runtime, hardware, installer, update-recovery, or boot-repair test is claimed.

## Current implementation snapshot

- [x] XFCE/X11 is the real desktop baseline; Nemo is the configured file manager.
- [x] Native Qt 6 Redro Control Center includes Overview, Applications, Desktop Widgets, System Settings, and Software Updates.
- [x] Replaced the flat Desktop Settings list with a searchable, categorized System Settings page; wired available XFCE tools and clearly marked Accounts and Privacy/Security gaps.
- [ ] Expand each category into dedicated Redro-native pages and detect actual device/service availability.
- [x] Redro Dark/Light GTK themes, Papirus icon selection, XFWM defaults, and Redro wallpaper are configured.
- [x] Conky clock, calendar, and system monitor widgets have show/hide, position tracking, and configuration import support.
- [x] Native first-login Welcome screen has shortcuts to Control Center, installer, and file manager; it can be reopened from Applications.
- [x] Initial Software Update Center lists repository updates with `checkupdates`; installation invokes `sudo pacman -Syu` in a terminal.
- [x] Desktop application bundle includes Firefox, GIMP, VLC, LibreOffice, Thunderbird, MPV, Evince, archive tools, Htop, Fastfetch, Git, curl, and wget.
- [ ] Keep Wine and Bottles as user-selectable optional compatibility software; do not add them or other specialist apps to the default ISO.
- [x] Live installer entry launches Archinstall's interactive text interface and runs a Redro post-install wrapper.
- [x] Build/deployment workflows exist for the native Qt application, Arch package, and GitHub Pages; ISO generation is paused.
- [x] Added a manual XFCE desktop recovery helper and Applications-menu launcher.
- [x] Expanded the XFCE panel profile with Redro, Nemo, terminal, task list, workspace pager, tray, audio, clock, and session actions.
- [x] Added source-side configuration validation tooling for panel plugins, launcher IDs, required packages, Conky autostart, and XFCE XML; it is no longer run by GitHub Actions.
- [x] Made Control Center page content scrollable to prevent content clipping on shorter displays; runtime layout validation remains open.

These checkmarks describe source/configuration implementation. They do **not** mean all corresponding runtime behavior has passed acceptance testing.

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

## Redro Control Center — Windows-style system settings parity

- [x] Replace the narrow Desktop Settings page with a structured System Control experience inspired by Windows Settings, while retaining native Linux/XFCE tools.
- [x] Add searchable settings controls and category groupings for System, Bluetooth & devices, Network & internet, Personalization, Apps, Accounts, Time & language, Gaming, Accessibility, Privacy & security, and System updates.
- [ ] System: display/resolution/scaling, sound/input/output, notifications, power/battery, storage, nearby/removable devices, multitasking/workspaces, and system information.
- [ ] Bluetooth & devices: Bluetooth adapter/devices, printers/scanners, mouse, keyboard, touchpad, USB/removable media, and connected devices; show unavailable hardware honestly.
- [ ] Network & internet: Wi-Fi, Ethernet, VPN, proxy, hotspot where supported, connection details, and network status.
- [ ] Personalization: Redro themes, colors, wallpaper, lock/login appearance where supported, fonts, icons, desktop, panel/taskbar, widgets, and window behavior.
- [ ] Apps: installed app discovery/search, default apps, launch-at-login, optional components, and a safe route to install/remove packages with authorization.
- [ ] Accounts: current user details, account/session settings, login behavior, and user management only through a dedicated authorized system tool.
- [ ] Time & language: date/time, timezone, regional formats, keyboard layouts, language/locale, and RTL settings.
- [ ] Accessibility: text size, contrast, keyboard access, screen reader, visual alerts, and pointer/keyboard assistance where supported.
- [ ] Privacy & security: screen lock, permissions, firewall status/configuration, security updates, and recovery information; never expose privileged changes without authorization.
- [ ] Add availability detection, disabled-state explanations, safe launch/error feedback, keyboard navigation, responsive layout, and complete Arabic/English localization.
- [ ] Do not label a setting as supported unless its underlying Linux tool/service exists and its action is wired and tested.
- Acceptance: each category is reachable, every displayed control has a real action or an explicit unavailable state, and core workflows pass live-session tests.

## Software Update Center — next iterations

- [ ] Move update listing, status, and errors fully into the native UI with robust timeout handling.
- [ ] Add an in-app transaction preview before package installation.
- [ ] Add update history and useful package/changelog details where reliable data is available.
- [ ] Add safe handling for privilege escalation and cancellation.
- [ ] Design and publish a signed Redro package repository before promising independent Redro app updates.
- [ ] Design a tested rollback/recovery strategy; do not claim rollback support before implementation and tests.

## Website, documentation, and release process

- [x] Refreshed the GitHub Pages homepage from the current main-branch architecture, implemented features, update behavior, compatibility policy, and honest development status.
- [ ] Record every test with commit SHA, workflow/run link, test environment, and result.
- [ ] Publish ISO checksum and build metadata only for the exact artifact being distributed.
- [ ] Define licensing before the first stable public release.
- [ ] Keep release status explicitly marked as development until all Critical gates pass.

## Build and user-test evidence log

| Date | Commit / run | Environment | Result |
|---|---|---|---|
| 2026-12-11 | Source commits through recovery helper | Repository inspection | Control Center launch path and XFCE recovery commands inspected; no live-session reproduction performed. |
| 2026-12-11 | Historical Actions run 48867012579 | GitHub Actions / linux-build | Historical build/test evidence only; Actions test jobs have since been removed at the project owner's request.ort tests passed. Compile/static CI only; no live XFCE runtime test. |
| 2026-12-11 | 37fb421 | Native Qt System Settings | Search now hides category headings with no matching controls and filters informational states for Accounts, Privacy/Security, and Gaming. CI run 48867661809 is in progress; runtime UI behavior remains unverified. |\n| 2026-12-11 | 1d19ef6, 545a787 | GitHub Pages homepage | Rebuilt bilingual homepage from main-branch architecture and current implementation; added a source-tree map, Control Center target, update behavior, app policy, installer status, and validation gaps. Source commits verified; live Pages deployment not yet verified. |
| — | — | Physical hardware | Not yet recorded. |
| — | — | Disposable-disk installation | Not yet recorded. |

## Next task

**Verify commit 37fb421 with the Native Qt CI workflow, then add a live-session test harness for non-destructive Control Center launch/reopen verification. Continue expanding System Settings only when each underlying tool/service is confirmed present; keep Wine and Bottles optional and out of the default ISO. Do not claim runtime acceptance without live-session evidence.
