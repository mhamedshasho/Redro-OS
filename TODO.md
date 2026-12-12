# Redro OS — Living TODO

Last reviewed: 2026-12-12  
Default branch: `main`

This is the project's active work queue and source of truth for the next engineering tasks.

## Working rules

1. Read this file before starting a task.
2. Work on the highest-priority unblocked item first unless the project owner changes the priority.
3. Inspect the current repository and runtime behavior before changing code; do not assume a feature is present or correct.
4. After every meaningful change, update this file in the same work session: record implemented work, source/build evidence when available, owner- or assigned-tester runtime results when supplied, newly discovered issues, and the next task.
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

- [x] KDE Plasma/X11 is the real desktop baseline; Dolphin is the configured file manager.
- [x] Native Qt 6 Redro Control Center includes Overview, Applications, Desktop Widgets, System Settings, and Software Updates.
- [x] Replaced the flat Desktop Settings list with a searchable, categorized System Settings page; wired available KDE Plasma tools and clearly marked Accounts and Privacy/Security gaps.
- [x] Refined the Control Center toward a Windows Settings-style layout: wider navigation rail, Home/Apps/Personalization/System/Update order, clearer search wording, device/network coverage, and concrete KDE module targets instead of opening the generic settings shell for every item.
- [ ] Expand each category into dedicated Redro-native pages and detect actual device/service availability.
- [x] Redro Dark/Light GTK themes, Papirus icon selection, KWin defaults, and Redro wallpaper are configured.
- [x] Native Qt clock, calendar, and system-monitor widgets have show/hide, drag-to-move, and per-widget position persistence; third-party configuration import is intentionally disabled.
- [x] Native first-login Welcome screen has shortcuts to Control Center, installer, and file manager; it can be reopened from Applications.
- [x] Initial Software Update Center lists repository updates with `checkupdates`; installation invokes `sudo pacman -Syu` in a terminal.
- [x] Desktop application bundle includes Firefox, GIMP, VLC, LibreOffice, Thunderbird, MPV, Evince, archive tools, Htop, Fastfetch, Git, curl, and wget.
- [ ] Keep Wine and Bottles as user-selectable optional compatibility software; do not add them or other specialist apps to the default ISO.
- [x] Live installer entry launches Archinstall's interactive text interface and runs a Redro post-install wrapper.
- [x] Build/deployment workflows exist for the native Qt application, Arch package, GitHub Pages, and experimental ISO artifacts.
- [x] Added a manual KDE Plasma desktop recovery helper and Applications-menu launcher.
- [x] Expanded the KDE Plasma panel profile with Redro, Dolphin, terminal, task list, workspace pager, tray, audio, clock, and session actions.
- [x] Added source-side configuration validation tooling for panel plugins, launcher IDs, required packages, widget autostart, and KDE Plasma XML; it is no longer run by GitHub Actions.
- [x] Made Control Center page content scrollable to prevent content clipping on shorter displays; runtime layout validation remains open.

These checkmarks describe source/configuration implementation. They do **not** mean all corresponding runtime behavior has passed acceptance testing.

Runtime acceptance items may be completed by the project owner, an assigned QA user, a VM/ISO tester, or a hardware tester. They are not all tasks that must be performed by the project owner personally. A feature is source-ready when its current implementation and commit history support it; runtime acceptance remains a separate evidence step.

## Official website refresh

- [x] Rebuilt the homepage with responsive Arabic/English layouts, Redro dark/red visual identity, and the official logo sourced from `images/logo for start.png` and bundled under `docs/assets/`.
- [x] Updated shared navigation branding to use the official logo across website sections.
- [x] Added Ventoy as the recommended reusable USB boot workflow; documented that the compressed split archive must be reassembled and extracted to a complete ISO before copying it to the Ventoy drive.
- [x] Updated release asset classification so compressed `.iso.xz` archives and numbered `.part-*` assets are recognized by the download center.
- [x] Synced the repository-root homepage with `docs/index.html`, which the Pages workflow copies during deployment.
- [ ] Confirm the GitHub Pages deployment completes and review the published homepage and download flow on mobile and desktop.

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
- [ ] Verify native Qt widgets can be dragged and remain at their chosen positions after logout/login.
- [x] Replace the legacy widget engine and external position watcher with a native Qt `redro-widget` executable for clock, calendar, and system monitoring.
- [x] Save each widget position in per-user QSettings and remove third-party configuration import.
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

- [x] Move update listing, status, and errors fully into the native UI with a non-blocking process and two-minute timeout.
- [x] Show readable package version transitions, update count, last-check time, and a responsive refresh state.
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
| 2026-12-12 | Working tree | Native Qt widgets replacement | Replaced the legacy widgets and external xdotool position watcher with `redro-widget`, added clock/calendar/system-monitor modes, drag-to-move behavior, QSettings position persistence, native autostart entries, and removed the old widget and xdotool from the ISO/package dependency lists. `cmake --build build/native-host --parallel 2` succeeds; live KDE behavior remains unverified. |
| 2026-12-12 | Working tree | Control Center Windows-style pass | Reworked the native Qt navigation labels and spacing, improved the settings search prompt and user-facing explanation, added Bluetooth/printer/USB/network-detail entries, and routed display, power, notifications, window, keyboard, language, accessibility, appearance, panel, and file-association actions to concrete KDE modules. `cmake --build build/native-host` now succeeds in the sandbox; live KDE/hardware behavior remains unverified. |
| 2026-12-12 | Working tree | Software Update Center enhancement | Replaced blocking `checkupdates` waits with an asynchronous Qt process and two-minute timeout; added readable installed-to-candidate version rows, alternating list styling, last-check time, and accurate post-terminal guidance. Native build succeeds; live repository and pacman transaction behavior remains unverified. |
| 2026-12-12 | 325196b | Website copy correction | Removed stale visible fallback text that still named Dolphin, the old Desktop Settings page, and obsolete ISO validation wording; the visible English copy now matches the updated language attributes. Root homepage change will deploy through the corrected Pages workflow. |
| 2026-12-12 | 031fa00 | Project status | Refreshed project status with live-user skeleton seeding, live-only installer shortcut, regional wallpaper coverage, latest-only development release publishing, and actual build/deployment evidence. |
| 2026-12-12 | 194994d / 2c5c9af / 0a0741d | Website refresh | Updated the deployed homepage source to show milestone 2026.5, the newest development prerelease rather than the older stable release, and direct ISO/checksum/build-metadata links. Corrected stale Dolphin, Control Center, bridge, and Actions descriptions; documented regional wallpapers. Fixed Pages deployment so root `index.html` is copied into `docs/index.html` and root homepage changes trigger deployment. GitHub Pages deployment runs 159 and 160 completed successfully. |
| 2026-12-12 | 3a51235 / cbbb530 / 732f3a3 / 3e147d9 / b565987 / 93b5862 | Live desktop and branding | Fixed desktop-entry argument quoting, packaged the installer launcher outside `/etc/skel` so it is available only in the live environment, and explicitly places it on the live user's desktop after copying the complete Redro skeleton. Applied the Redro logo to the Control Center and Welcome entries; expanded the VM acceptance checklist for live-user provisioning and installer visibility. Build and live-session verification pending. |
| 2026-12-12 | Local static validation | Shell syntax | `bash -n` passed for the live-user provisioning script and the hardened development-release verification/publish shell block. This is syntax validation only, not a VM or runtime test. |
| — | — | Physical hardware | Owner testing not yet reported. |
| — | — | Installed-system boot | Owner testing not yet reported. |

## Phase 1 — Widgets and regional wallpapers (2026-12-12)

- [x] Stop the live-user `.SDDMrc` from forcing `redro-wallpaper.svg` after KDE Plasma starts; the first-login governorate selection is now allowed to remain active. The default wallpaper remains supplied by the packaged `/etc/skel` configuration.
- [x] Correct widget position persistence: capture only visible widget windows, do not rewrite the initial position at login, and atomically save a position only after a stable user move.
- [ ] Owner: verify Aleppo and outside-Syria wallpaper choices remain after the first login and after reboot.
- [ ] Owner: drag each widget, log out/in, and confirm positions remain stable without drifting downward.
- [ ] Build an ISO from this phase branch before moving to the desktop-shell migration.
- Source commits: `b9afec0a709437083ac557dd38b171216dfb6b9d` (widget watcher), `a76ee5a19a3e872efcdfde554ad1871596e156dd` (live-user wallpaper preservation).
- No runtime test, ISO build, or hardware acceptance is claimed.

## Mission 2 — Redro desktop and taskbar

- [x] Add a real KDE Plasma desktop containment and bottom panel profile to the Redro skeleton.
- [x] Configure Redro Start, pinned Control Center/Dolphin/Konsole/Redro launchers, task manager, workspace pager, system tray, and clock.
- [x] Keep the profile Plasma-native; no legacy desktop session or launcher is used.
- [x] Ensure the live-user provisioning service copies the complete skeleton so the panel is available in the live session.
- [ ] Verify the panel at 1024×768 and 1366×768 in a rebuilt ISO/VM; source checks are not runtime acceptance.

## Mission 3 — Icons and Dolphin

- [x] Keep Dolphin as the XDG default for directory browsing and Redro launcher shortcuts.
- [x] Package the Redro Start logo in both pixmaps and hicolor application-icon locations.
- [x] Add KIO extras to the ISO and Redro package for KDE network, archive, and removable-media integration.
- [ ] Verify Arabic filenames, removable media, archives, and open-file dialogs in a rebuilt live session.

## Next task

**Mission 3 is implemented in source and package configuration. Missions 4–10 are source-ready where marked complete; the remaining work is assigning ISO/VM, desktop, and hardware validation to the owner or appropriate testers and recording their evidence.**

## Missions 4–6 — Welcome, Installer, and Control Center

- [x] Welcome launches on first login as a full Redro onboarding screen, offers Control Center/Installer/Dolphin/Updates actions, and supports reopening from Applications.
- [x] Welcome provides Syrian governorate selection with an outside-Syria fallback and applies the selected wallpaper through KDE Plasma tools.
- [x] Installer now opens a Redro graphical wizard for name, username, country, keyboard, disk detection, Windows detection, and erase/alongside/manual choices before invoking the real Archinstall engine.
- [x] Automatic erase mode generates a reviewed Archinstall disk configuration; Windows/Manual modes preserve existing partitions and show Archinstall's partition review instead of guessing disk geometry.
- [x] Post-install applies the Redro package, services, skeleton defaults, user full name, and GRUB branding after installation.
- [x] Control Center exposes native KDE settings, desktop personalization, applications, and system information without presenting fake unsupported controls.
- [ ] End-to-end Welcome, Installer, Windows-preserving partition review, first reboot, and hardware-control acceptance remains pending ISO/VM or assigned-tester testing.

## Mission 7 — Update Center

- [x] Update Center previews repository updates with `checkupdates` and handles normal timeout/error results.
- [x] Add package-lock, root-storage, and NetworkManager readiness preflight before repository checks.
- [x] Keep installation authorization explicit and launch `pacman -Syu` in Konsole for visible transaction output.
- [ ] Add transaction history and tested recovery/rollback before promising Redro repository updates.

## Next task

**Missions 1–7 are implemented in source and profile checks. Next: Mission 8 — audit included software, autostart behavior, and measured performance, then synchronize the release documentation for Missions 9–10. Runtime and hardware acceptance remain open.**

## Mission 8 — Programs and performance

- [x] Keep the curated desktop application bundle and core media/productivity tools in the ISO manifest.
- [x] Remove the duplicate GTK NetworkManager applet; Plasma NM remains the native panel/network integration.
- [x] Audit Redro autostart entries: only Plasma-scoped Redro widgets, display initialization, polkit, and Welcome are enabled.
- [x] Keep Wine/Bottles and specialist compatibility software optional rather than increasing the default ISO footprint.
- [ ] Measure idle RAM/CPU, startup, and widget cost on a documented live system before publishing hardware guidance.

## Missions 9–10 — Website, documentation, and ISO 2026.5

- [x] Keep root and Pages website content aligned with the KDE/Redro architecture and development-only release policy.
- [x] Remove stale legacy-desktop wording from the user-facing experience page and KDE defaults guide.
- [ ] Build the latest ISO through Actions, verify artifact/checksum metadata, and assign/complete boot testing in QEMU/noVNC.
- [ ] Keep stable-release and runtime acceptance claims blocked until actual boot/install testing succeeds.

**Missions 1–9 source/documentation work is implemented or audited. Mission 10 remains the final build and runtime gate; no ISO boot or installed-system success is claimed yet. These runtime checks can be performed by assigned testers rather than the project owner alone.**

## Update checker timeout correction (2026-12-12)

- [x] Preserve the timeout state when the two-minute timer kills the asynchronous `checkupdates` process; the subsequent Qt `finished` signal no longer overwrites the timeout message with a generic process-error message.
- [ ] Confirm the timeout and recovery messaging in a live desktop session; no runtime test is claimed by this source change.
- Source commit: `56991e915c0982eab7cfb691540e066980c85e35`.

## Next task

**Continue the Control Center reliability pass by reviewing asynchronous process error/exit handling and checking that each failure path restores the correct button state. Keep runtime acceptance separate from source/build evidence.**

## Update checker process lifecycle hardening (2026-12-12)

- [x] Keep Refresh disabled while a timed-out update-check process is being stopped, preventing overlapping checks.
- [x] Stop the timeout timer and schedule QProcess cleanup when the checker fails to start.
- [ ] Verify timeout, failed-start, and recovery behavior in a live desktop session.
- Source commit: `32a5cd89b04964f576d85065e0e36334fd6b120d`.


## Installer temporary credential handling (2026-12-12)

- [x] Give each installer run a unique private temporary directory instead of reusing a predictable shared path under /tmp.
- [x] Set a restrictive umask and remove the generated Archinstall credentials/configuration files on normal exit, cancellation, and handled termination signals.
- [x] Avoid replacing the installer shell with the post-install wrapper so the cleanup trap still runs.
- [ ] Verify cancellation and failure cleanup on a live ISO; no runtime cleanup test is claimed.
- Source commit: `d5515c0c297b2de9e29843fd794274a8665152cf`.

## Next task

**Continue C4 installer reliability: verify the exact Archinstall configuration/credentials schema and post-install mount lifecycle against the version bundled in the ISO; fix source-level mismatches before any disposable-disk installation is attempted.**


## Installer password lifetime reduction (2026-12-12)

- [x] Clear the shell variables containing the entered password, confirmation, combined form response, and generated password hash immediately after the private Archinstall credential file has been written.
- [ ] Verify cancellation, error, and completion cleanup in a live ISO; no runtime test is claimed.
- Source commit: `c7e75fe702291f35635537d31d8c8deb6ebe5bb9`.


## Installer Archinstall configuration alignment (2026-12-12)

- [x] Use an explicit Zram configuration object (`enabled` and `algorithm`) matching the Archinstall 4.5 sample; the reviewed parser also accepts the legacy boolean form.
- [x] Apply country-specific timezone defaults for Syria, Germany, France, the United Kingdom, and the United States; retain UTC for the explicit choose-later option.
- [x] Record the Archinstall package version installed in the ISO build environment in `BUILD-INFO.txt`.
- [ ] Confirm the ISO root filesystem contains the same Archinstall package version and validate the generated configuration against it before installation acceptance.
- [ ] Confirm the generated credentials/configuration are accepted by the exact ISO-bundled Archinstall version in a disposable VM; no installer runtime test is claimed.
- Reference reviewed: Archinstall 4.5 `examples/config-sample.json` and `archinstall/lib/models/users.py`.
- Source-level changes only; no live installation or disk operation was performed.


## Post-install home ownership scope (2026-12-12)

- [x] Remove recursive ownership rewriting of the entire installed home directory.
- [x] Copy `/etc/skel` as the matching installed user with ownership preservation disabled, so newly copied skeleton files are owned by that user while unrelated existing files retain their original ownership.
- [x] Skip home directories that do not map to an installed user account.
- [ ] Verify skeleton copy, existing-file preservation, and post-install completion on a disposable VM; no runtime installation test is claimed.
- Source change only; no target disk was modified.


## Archinstall disk configuration safety correction (2026-12-12)

- [x] Remove the incomplete `disk_config` payload that selected a disk and set `wipe=true` without supplying a valid partition layout.
- [x] Remove unattended `archinstall --silent` execution from the erase-disk path.
- [x] Require Archinstall interactive disk/layout selection and its own final configuration confirmation for every installation mode.
- [x] Show mode-specific instructions to reselect the same target disk, use default layout for erase, and preserve Windows/EFI/recovery partitions for alongside mode.
- [ ] Verify erase/default-layout, Windows-preserving/manual, cancellation, and post-install flows in a disposable VM; no installation test is claimed.
- Source review against Archinstall 4.5 `archinstall/scripts/guided.py`, `archinstall/lib/disk/disk_menu.py`, `archinstall/lib/disk/default_layouts.py`, and `archinstall/lib/models/device.py`.


## ISO Archinstall version provenance (2026-12-12)

- [x] Extend the ISO build metadata to record the Archinstall version from the actual staged ISO root filesystem package database, separately from the builder-container version.
- [x] Make the build fail if the ISO root filesystem package database or its Archinstall package record is missing, rather than silently publishing incomplete provenance.
- [ ] Confirm the new metadata step succeeds in a completed ISO build and compare the builder and ISO versions.
- [ ] Validate the generated installer config and credentials against that exact ISO-bundled version before disposable-VM installation acceptance.
- Workflow source change only; no ISO artifact or installer runtime validation is claimed yet.


## ISO build hang protection (2026-12-12)

- [x] Add a 120-minute job timeout and a 90-minute timeout specifically to Archiso image assembly so a stalled ISO build fails visibly instead of remaining in progress indefinitely.
- [ ] Confirm the timeout configuration in a completed Actions run; diagnose any Archiso failure from its job logs and repair the underlying cause before publishing.
- Workflow source change only; the existing Build #80 remains unresolved and has no uploaded artifact. No ISO build, boot, or installation success is claimed.

## Development ISO compressed publishing (2026-12-12)

- [x] Update the development-release publisher to compress the verified ISO using XZ preset `-6` with multithreaded compression (`-T0`) for faster publishing with a SHA-256 integrity check.
- [x] Verify the compressed archive by decompressing it in the publishing job and comparing the resulting ISO SHA-256 with the original build artifact before release upload.
- [x] Split every published compressed ISO archive into exactly three numbered parts; enforce the GitHub per-asset size ceiling and publish SHA-256 checksums plus reassembly instructions.
- [x] Preserve the original ISO SHA-256 verification and include compressed archive provenance in BUILD-INFO.
- [ ] Confirm the next successful main ISO build triggers the updated publisher and that the compressed release assets can be downloaded, reassembled if needed, decompressed, and verified by the owner.
- Workflow source change only; the existing published development release has not been replaced by this change. No physical boot or installation test is claimed.


## Three-part ISO download delivery (2026-12-12)

- [x] Publish every development ISO compressed archive as exactly three consecutive numbered parts (`.part-001`, `.part-002`, `.part-003`) instead of allowing two or a variable number of parts.
- [x] Enforce exactly three output parts and fail publishing if any part exceeds GitHub's 1800 MiB safety ceiling.
- [x] Generate a SHA-256 manifest for all three parts and retain the original compressed-archive and ISO checksum verification.
- [x] Keep the release website's download UI data-driven; it already enumerates all numbered parts and builds the Windows/Linux reassembly commands from the release assets.
- [ ] Confirm a newly built release publishes all three assets and the owner can reassemble, decompress, and verify the ISO.
- Workflow source change only; no new ISO build, release, or physical boot is claimed yet.


## Multi-page website rebuild (2026-12-13)

- [x] Rebuilt the homepage as a project portal instead of one long scrolling brochure.
- [x] Added dedicated About, Features, Desktop, Applications, and Technology pages.
- [x] Unified navigation across homepage, downloads, users, developers, updates, Wine, and project-data pages.
- [x] Added a dedicated project-origin story, system stack overview, desktop explanation, and current-vs-planned feature descriptions.
- [x] Added Syrian identity and flag artwork to the shared page headers and homepage.
- [x] Kept the public website focused on product, desktop, applications, technology, downloads, and community rather than security-focused marketing.
- [x] Updated the repository README website directory.
- [ ] Review the deployed pages visually on desktop and mobile after Pages deployment.
- [ ] Keep all feature descriptions aligned with the actual source tree and project status; never imply an unverified feature is complete.
- Public wording must not promise absolute or 100% security, universal hardware compatibility, or stable-release readiness. Describe implemented behavior and remaining validation accurately.
