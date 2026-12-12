# Redro OS — Living TODO

Last reviewed: 2026-12-12  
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
- [x] Replaced the removed ISO workflow with a build-only ISO workflow; successful main-branch builds now trigger a separate development-prerelease publisher.
- [x] Keep GitHub Actions limited to build/package/deployment work; all real boot, install, desktop, and hardware testing is performed by the project owner.

## Package build workflow

- [x] Corrected the package recipe and workflow so a build uses the triggering branch instead of silently cloning main.
- [ ] Keep package workflow focused on producing the Arch package artifact; no test job is required.

## Branch consolidation notes

- Reviewed all 11 non-main branches against the current main tree.
- The current main already contains the core Welcome, Dolphin, KDE Plasma panel, display initialization, widgets, and manual desktop-recovery foundations; older branch copies are not safe to merge wholesale because they are divergent and include superseded workflow changes.
- Added a release acceptance matrix, hardware compatibility guide, runtime QA checklist, live test report template, signed repository operations design, and KDE Plasma defaults guide from useful branch work, updated to match current main and clearly mark unverified behavior.
- These are documentation additions only; no runtime, hardware, installer, update-recovery, or boot-repair test is claimed.

## Current implementation snapshot

- [ ] KDE Plasma 6 is the only target desktop; the KDE migration is under development on `work/kde-plasma-migration` and is not yet build- or runtime-verified.
- [x] Native Qt 6 Redro Control Center includes Overview, Applications, Desktop Widgets, System Settings, and Software Updates.
- [x] Replaced the flat Desktop Settings list with a searchable, categorized System Settings page; wired available KDE Plasma tools and clearly marked Accounts and Privacy/Security gaps.
- [ ] Expand each category into dedicated Redro-native pages and detect actual device/service availability.
- [x] KDE migration branch adds Breeze color schemes, Papirus icon defaults, low-effect KWin configuration, and a one-time Redro wallpaper initializer.
- [x] Conky clock, calendar, and system monitor widgets have show/hide, position tracking, and configuration import support.
- [x] Native first-login Welcome screen has shortcuts to Control Center, installer, and file manager; it can be reopened from Applications.
- [x] Initial Software Update Center lists repository updates with `checkupdates`; installation invokes `sudo pacman -Syu` in a terminal.
- [x] Desktop application bundle includes Firefox, GIMP, VLC, LibreOffice, Thunderbird, MPV, Evince, archive tools, Htop, Fastfetch, Git, curl, and wget.
- [ ] Keep Wine and Bottles as user-selectable optional compatibility software; do not add them or other specialist apps to the default ISO.
- [x] Live installer entry launches Archinstall's interactive text interface and runs a Redro post-install wrapper.
- [x] Build/deployment workflows exist for the native Qt application, Arch package, GitHub Pages, and experimental ISO artifacts.
- [x] Replaced the old desktop recovery helper with KDE Plasma shell/KWin recovery commands.
- [ ] Design and package the Redro KDE panel layout, Start launcher, task manager, tray, audio, clock, and workspace controls.
- [x] Added source-side configuration validation tooling for panel plugins, launcher IDs, required packages, Conky autostart, and KDE Plasma XML; it is no longer run by GitHub Actions.
- [x] Made Control Center page content scrollable to prevent content clipping on shorter displays; runtime layout validation remains open.

These checkmarks describe source/configuration implementation. They do **not** mean all corresponding runtime behavior has passed acceptance testing.

## Critical — release blockers

### C1. Desktop crash and session recovery
- [x] Inspect the Control Center launch path and confirm it is a separate desktop process, not the KDE Plasma session manager.
- [x] Add a manual recovery entry to restart KDE Plasma panel/window manager/desktop components without intentionally logging out.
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
- [ ] Verify the expanded panel layout in a live KDE Plasma session at 1024×768 and 1366×768.
- [ ] Confirm every panel launcher and plugin loads without missing-plugin warnings.
- [ ] Verify Control Center pages scroll and remain reachable at 360×480, 768×600, and desktop sizes.

### H1. GPU and display compatibility
- [ ] Test the live desktop with available Intel, AMD, and NVIDIA configurations where practical.
- [ ] Verify fallback behavior when accelerated graphics are unavailable.
- [ ] Fix default resolution selection and scaling behavior.
- [ ] Verify display hot-plug and monitor switching do not leave windows or panels inaccessible.
- Acceptance: supported test configurations reach a usable desktop; display switching preserves access to the interface.

### H2. File manager
- [ ] Verify Dolphin is the actual default for desktop folders, open-file actions, and launcher shortcuts.
- [ ] Test common file operations, removable drives, archives, and Arabic filenames.
- [ ] Remove or correct conflicting file-manager defaults.
- Acceptance: Dolphin opens consistently and basic file operations work in a live and installed session.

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
- [x] Correct the widget position watcher so it does not rewrite saved positions during initial startup, ignores invisible windows, and writes position updates atomically. Source change only; live drag/restart behavior remains unverified.
- [ ] Verify imported widget configuration is validated and malformed files cannot break desktop startup.
- [ ] Improve widget add/remove and visibility controls.
- Acceptance: widget operations are reversible and do not crash or block KDE Plasma.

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

- [x] Replace the narrow Desktop Settings page with a structured System Control experience inspired by Windows Settings, while retaining native Linux/KDE Plasma tools.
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
- [ ] Record real test results only when the project owner reports them, including commit, device/VM environment, and outcome.
- [x] Add automatic GitHub development prerelease publishing for successful main ISO builds, including SHA-256 checksum and build metadata.
- [x] First automated development prerelease published: [v2026.5-dev.43](https://github.com/mhamedshasho/Redro-OS/releases/tag/v2026.5-dev.43), with ISO, SHA-256 checksum, and build metadata. Subsequent workflow hardening adds artifact/source-commit verification and duplicate-publication protection.
- [ ] Define licensing before the first stable public release.
- [ ] Keep release status explicitly marked as development until all Critical gates pass.

## Build and user-test evidence log

| Date | Commit | Environment | Result |
|---|---|---|---|
| 2026-12-11 | Workflow policy commits | GitHub repository | Removed automated test and VM workflows. Native Actions build only; Pages Actions deploy only; successful main ISO builds publish development prereleases, never stable releases. |
| 2026-12-11 | 2eb414b | Native Qt source | Added updater preflight checks for an existing pacman lock, required commands, and root-storage readiness. Source implementation only; runtime behavior awaits owner testing. |
| 2026-12-11 | 48871059554 | ISO build workflow | Native package compile exposed an ambiguous Qt `QList::append` initializer; corrected in commit `1336294`. |
| 2026-12-11 | 48871230075 | ISO build workflow | Native package built and staging succeeded. Archiso then failed because the GitHub job container could not mount `/proc`; enabled privileged container mode for the next build attempt in commit `8c1bfaf`. |
| 2026-12-11 | 8cb1f2e / 4fdbd7f | Documentation audit | Corrected stale VM instructions (Dolphin/Calamares) to match Dolphin and the Archinstall TUI; clarified the experimental ISO build and development-only release policy. Compared all 11 non-main branches with main; branches are divergent, and no wholesale merges were made. |
| 2026-12-12 | 66d3e59 / 6a37aac / a81bed6 | Development release automation | ISO checksum files now use portable basenames and build metadata records the exact source commit and run ID. The publisher validates the ISO/checksum/metadata and skips duplicate tags; the latest-run guard now uses the GitHub Actions REST API because `gh run list` requires a checked-out Git repository in the workflow-run context. First successful prerelease v2026.5-dev.43 is available. Earlier publisher runs for ISO runs 40–42 failed with GitHub API HTTP 403; run 43 succeeded. Latest publisher attempt exposed that `gh run list` cannot run without checkout; replaced it with `gh api`. The corrected guard was exercised by publisher runs 10 and 11 and correctly skipped stale ISO runs 47 and 49 because build run 53 was newer. ISO run 53 has passed package build and staging; Archiso image assembly remains in progress. |
| 2026-12-11 | ef02765 / 881dc4a / d3c1385 / a49073a / afd106b / 9f9b445 | Regional wallpaper and Start menu | Added first-login governorate selection for all 14 Syrian governorates, the outside-Syria Redro default option, packaging for the 10 existing regional photos, and the Redro Start logo. Configured the KDE Plasma applications menu to use the packaged Redro icon-theme entry and installed it in hicolor plus pixmaps. Rural Damascus, Idlib, Daraa, and As-Suwayda currently fall back to the Redro default because dedicated photos are not present in the repository. Source changes are not runtime-verified. |
| 2026-12-12 | 54378ef | Live session setup | Found that the live-user setup copied only the Welcome autostart entry from `/etc/skel`, leaving the configured KDE Plasma panel, themes, wallpaper, widgets, and desktop launcher out of the live user's home. Updated setup to seed the full skeleton tree and assign ownership to the live user. Build and live-session verification pending. |
| 2026-12-12 | 615ec15 | Deployed homepage source | Synced the committed `docs/index.html` with the corrected root homepage. Verified the deployed source copy has the 2026.5 milestone and development-release loader, with stale Dolphin, old settings-page, and old workflow wording removed. GitHub Pages deployment run 163 completed successfully. |
| 2026-12-12 | 325196b | Website copy correction | Removed stale visible fallback text that still named Dolphin, the old Desktop Settings page, and obsolete ISO validation wording; the visible English copy now matches the updated language attributes. Root homepage change will deploy through the corrected Pages workflow. |
| 2026-12-12 | 031fa00 | Project status | Refreshed project status with live-user skeleton seeding, live-only installer shortcut, regional wallpaper coverage, latest-only development release publishing, and actual build/deployment evidence. |
| 2026-12-12 | 194994d / 2c5c9af / 0a0741d | Website refresh | Updated the deployed homepage source to show milestone 2026.5, the newest development prerelease rather than the older stable release, and direct ISO/checksum/build-metadata links. Corrected stale Dolphin, Control Center, bridge, and Actions descriptions; documented regional wallpapers. Fixed Pages deployment so root `index.html` is copied into `docs/index.html` and root homepage changes trigger deployment. GitHub Pages deployment runs 159 and 160 completed successfully. |
| 2026-12-12 | 3a51235 / cbbb530 / 732f3a3 / 3e147d9 / b565987 / 93b5862 | Live desktop and branding | Fixed desktop-entry argument quoting, packaged the installer launcher outside `/etc/skel` so it is available only in the live environment, and explicitly places it on the live user's desktop after copying the complete Redro skeleton. Applied the Redro logo to the Control Center and Welcome entries; expanded the VM acceptance checklist for live-user provisioning and installer visibility. Build and live-session verification pending. |
| 2026-12-12 | Local static validation | Shell syntax | `bash -n` passed for the live-user provisioning script and the hardened development-release verification/publish shell block. This is syntax validation only, not a VM or runtime test. |
| — | — | Physical hardware | Owner testing not yet reported. |
| — | — | Installed-system boot | Owner testing not yet reported. |

## Phase 1 — Widgets and regional wallpapers (2026-12-12)

- [x] Stop the live-user `.xinitrc` from forcing `redro-wallpaper.svg` after KDE Plasma starts; the first-login governorate selection is now allowed to remain active. The default wallpaper remains supplied by the packaged `/etc/skel` configuration.
- [x] Correct widget position persistence: capture only visible widget windows, do not rewrite the initial position at login, and atomically save a position only after a stable user move.
- [ ] Owner: verify Aleppo and outside-Syria wallpaper choices remain after the first login and after reboot.
- [ ] Owner: drag each widget, log out/in, and confirm positions remain stable without drifting downward.
- [ ] Build an ISO from this phase branch before moving to the desktop-shell migration.
- Source commits: `b9afec0a709437083ac557dd38b171216dfb6b9d` (widget watcher), `a76ee5a19a3e872efcdfde554ad1871596e156dd` (live-user wallpaper preservation).
- No runtime test, ISO build, or hardware acceptance is claimed.

## KDE-only migration — active branch

- [x] Replace XFCE package selections with KDE Plasma 6, SDDM, Dolphin, Konsole, KWin, Plasma NetworkManager/Audio, and KDE system tools in the migration branch.
- [x] Configure SDDM autologin for the temporary live account and remove the old getty/startx XFCE path.
- [x] Give the live account a live-only password and require that password for sudo; remove passwordless sudo.
- [x] Port first-login wallpaper application to Plasma and add a one-time default wallpaper initializer that does not overwrite a completed governorate selection.
- [x] Move Redro widget and Welcome autostart entries to KDE sessions.
- [x] Replace XFCE settings commands and terminal/file-manager launchers in the native Control Center with KDE KCM, Konsole, and Dolphin.
- [x] Add low-resource KWin defaults with compositing and heavy effects disabled.
- [ ] Verify all package names and dependency resolution in a clean Arch build.
- [ ] Complete the KDE panel layout and apply the Redro Start logo to the application launcher.
- [ ] Verify Conky widgets remain movable and their positions persist under KWin.
- [ ] Build the KDE ISO and have the project owner perform real boot, display, installer, and hardware testing.
- [ ] Remove any remaining XFCE references from website pages, developer docs, build scripts, and unused files.
- No KDE ISO build or runtime acceptance is claimed yet.

## Next task

**Finish the KDE-only source migration, audit every remaining XFCE reference and dependency, then build a dedicated KDE ISO for owner testing. Do not merge to main or publish a release until the migration branch has been reviewed and the build succeeds.**
