# Redro OS — Project Status

## Current development phase

**ISO builds and ISO releases are paused.** The project is now focused on completing and validating the native frontend and backend before producing another image. The ISO workflow is intentionally disabled; do not enable it as part of routine frontend/backend work.

## Implemented foundations

- The System Updates page now reports Arch, Flatpak, optional Snap, optional AUR-helper, AppImage, and Redro release-channel status separately. Flatpak and FUSE2 are included for app-format compatibility; Flathub setup is user-approved. AUR recipes remain untrusted community build scripts, Snap is optional and not bundled, and AppImage updates remain publisher-specific.


- Arch Linux base and Archiso live profile are present in the repository, but image generation is on hold.
- XFCE and SDDM packages are configured as the live desktop session.
- Initial XFCE defaults are staged in the skeleton user's xfconf channels: Adwaita dark appearance, font rendering and cursor defaults, four workspaces, compositor settings, desktop icon visibility, and session logout behavior.
- Nemo and Papirus icon-theme packages are staged in the live package list. New-user XFCE defaults select Nemo as the preferred file manager and Redro-Papirus-Dark as the icon theme; the Redro variants inherit Papirus and add branded Redro icons. Source-level configuration is committed, while clean-image and live-session validation remain pending.
- A native XFCE panel profile is staged with the Whisker application menu, Redro-branded start icon, task list, system tray, and 24-hour clock. The Whisker plugin is explicitly included in the live package list; the image workflow stages `images/logo for start.png` into the hicolor icon theme.
- Three independent Conky widgets are configured for the XFCE live-session user: clock/date, calendar, and CPU/memory/root-disk monitor. They launch separately at login and use normal movable windows.
- NetworkManager, hardware inventory tools, Mesa, firmware, CPU microcode, and ZRAM are included in the live profile.
- Repository-root Redro artwork is staged for later image integration: logo and icon contact sheet.
- Read-only `redro-hardware-scan` inventories PCI graphics/network/audio, USB devices, block storage, network interfaces, and kernel details.
- Rust bridge core validates protocol v1 requests, request identifiers, exact method parameters, desktop-entry identifiers, and message size.
- Native Qt 6 host code provides an initial control-center interface and uses GLib/GIO to enumerate and launch visible desktop applications through desktop-entry identifiers. The catalog is alphabetically sorted, refreshed when the Applications page opens, displays available themed icons, and shows an explicit empty-search state; catalog memory is released when the window closes.
- The Control Center's file-manager shortcut launches Nemo, matching the XFCE preferred-application and XDG folder defaults.
- The installed-app catalog now captures application descriptions. Control Center search matches both application names and descriptions, and the launcher ignores the non-actionable empty-results row.
- The overview reads processor model, memory usage, system uptime, kernel, desktop session, root filesystem free space, battery availability, NetworkManager connectivity, and audio output status using read-only system interfaces and optional command-line status tools.
- Overview quick actions navigate to the Redro-native Network and Sound pages.
- Redro Control Center defaults to Arabic with right-to-left layout; users can switch to English in Personalization. Arabic translation is included across the native pages, while upstream XFCE dialogs use their installed translations and still require live-session review. Arabic translation has been added across the Control Center, with remaining labels and third-party application localization still requiring manual review. Small-screen visual validation remains open.
- A first-run native Qt welcome wizard is implemented with a redesigned Redro-branded layout, bilingual Arabic/English greeting, governorate selector, large regional artwork preview, saved preferences, and Redro Dark/Light appearance selection. Dedicated artwork now exists for all 14 governorates: ten supplied PNGs plus four new regional SVG illustrations. It persists the selected region and appearance, applies a matching GTK accent palette, switches Redro-Papirus-Dark/Redro-Papirus icons, and updates the XFCE wallpaper.
- The live profile autostarts the welcome wizard on the first XFCE login and includes a menu launcher for reopening it. The live ISO workflow now builds and stages the native Qt shell and supplied regional artwork; ISO generation remains disabled pending owner approval and runtime validation.
- The Rust bridge validator implements the documented v1 request contract, method parameters, and C ABI validation codes in `docs/BRIDGE_API.md`. Runtime service integration and manual validation remain open.
- The native host and Arch package have build workflows. Automated test workflows are intentionally excluded from the current owner-requested process; compilation is not runtime verification. Changes are validated through successful builds followed by manual checks in a real XFCE session.
- `docs/BRIDGE_API.md`, `docs/FIXES.md`, and `docs/KNOWN_PROBLEMS.md` track the current contract and verified development status.

- The live image defaults to `ar_SY.UTF-8`, with `en_US.UTF-8` generated as an available fallback. Noto fonts are included for Arabic glyph coverage; the desktop language selector still controls Redro Control Center language and RTL/LTR direction.

## XFCE settings integration

- The Control Center includes a dedicated **More settings / إعدادات إضافية** page that groups native XFCE dialogs for appearance, desktop background/icons, window manager, session/startup, default applications, accessibility, and the complete XFCE settings manager.
- These are launchers for existing XFCE tools, not replacement implementations. Arabic guidance is provided in Redro; individual dialogs use their upstream translations where available.
- The live package profile and Redro package dependencies explicitly include `xfce4-settings`, `xfce4-power-manager`, and `exo` for the relevant settings tools.
- Build verification and manual runtime checks are required to confirm every executable is present in the installed session.

## Frontend decision

- XFCE is the selected desktop environment; Redro-specific control-center UI is a separate native Qt 6 application.
- The HTML/CSS/JavaScript desktop is a visual prototype only; it is not the OS and must not be presented as the production desktop.
- The earlier GTK4 host has been superseded by the XFCE/Qt 6 architecture. No WebKit or browser runtime is part of the production desktop.
- XFCE is the real desktop environment and remains the usable desktop baseline while Redro's optional Qt control center is developed.
- The GitHub Pages website remains a documentation/download portal only.

## Backend decision

- Keep the Rust bridge core small and strictly validated.
- Keep normal user-session operations separate from privileged administration.
- Do not add arbitrary shell execution, arbitrary file access, package-manager commands, or root access to the UI bridge.
- Package updates, installer operations, power controls, and account management need independent authorization designs and explicit user confirmation.
- No AI components are part of the initial OS.

## Known gaps

| Area | Current state | Required work |
|---|---|---|
| Native frontend | Initial Qt control center and first-run welcome wizard implemented | Complete and manually validate the optional native Qt 6 Redro control center and welcome flow in an XFCE session. |
| Backend API | Request protocol v1 and validator error codes documented; documented Rust request validation contract | Freeze response schemas, implement a running service/transport, and define timeout/reconnect behavior. |
| App catalog | Sorted discovery, name/description search, themed icons, launch feedback, category filters, persistent favorites, and empty state | Validate category accuracy, desktop-entry icon resolution, favorite persistence, and application launching in a real XFCE session. |
| System status | Read-only CPU, memory, uptime, kernel, session, storage, battery, network, and audio summaries | Complete manual runtime verification on supported hardware and audio/network stacks. |
| Desktop widgets | Three independent movable Conky widgets configured | Verify dragging, window controls, scaling, calendar availability, startup, and resource use in a real XFCE session. |
| Settings | XFCE defaults, Redro-branded panel, first-run regional welcome wizard, Redro Dark/Light presets, Papirus variants, native settings launchers | Verify panel plugin loading, regional wallpaper selection/fallback, GTK palette, theme persistence, Arabic translation, responsive behavior, and runtime behavior in a real XFCE session. |
| Package updater | Not implemented | Design signed metadata, transaction previews, changelogs, and a narrowly scoped privileged service. |
| Installer | Not implemented | Complete installer research and authorization design; perform manual disposable-VM validation when implementation begins. |
| Hardware validation | Scanner only | Manually verify representative graphics, Wi-Fi, audio, storage, and power behavior. |
| Windows compatibility | multilib repository section is present in the Archiso pacman configuration; Wine tools are not in the ISO package list | Design an optional Wine/Bottles/Winetricks package set, per-app prefixes, graphics paths, and application-specific compatibility reports; validate manually before release. |

## Completion gate before ISO resumes

1. Native Qt 6 control center builds and is manually verified to launch in an XFCE session.
2. Backend API contracts are documented and reviewed; runtime integration is manually validated.
3. Frontend-to-backend integration works without WebKit or a browser runtime.
4. App discovery and launch are verified in a real Linux session.
5. Error handling, accessibility, keyboard navigation, and RTL behavior are reviewed.
6. No unsafe privileged operation is exposed through the unprivileged bridge.
7. Project owner explicitly approves resuming ISO builds.

## Costs

The project currently relies on GitHub repository hosting, GitHub Pages, Actions, and Releases. Availability, quotas, artifact retention, and storage limits depend on GitHub's current plan and policies. Practical costs include developer time, electricity, internet access, and validation hardware. No paid subscription or user fee is currently announced.

## Team

- **Mhamed Shasho** — project creator.
- **Safaa Alkadoar (صفاء القدور)** — mother; acknowledged with love and gratitude.
- **Husain Sha Sho (حسين شاشو)** — father; acknowledged with love and gratitude.

**Redro** is the project/team identity. The family acknowledgements do not imply technical roles or endorsements beyond what is stated here.


## Redro-native network and sound surfaces

- Network page: NetworkManager status, saved connection profiles, connect/disconnect actions, Wi-Fi radio enable/disable, and manual refresh. The Arch package now declares NetworkManager, PipeWire, WirePlumber, pipewire-pulse and libpulse runtime dependencies. Page commands run asynchronously through QProcess, with stale callbacks ignored after navigation; no shell command concatenation is used.
- Sound page: lists PipeWire/PulseAudio-compatible output and input devices, switches the default sink/source, adjusts the default output in 5% increments, and toggles output/microphone mute through WirePlumber's `wpctl`.
- These are Redro-owned Qt interfaces; NetworkManager and PipeWire remain the system services underneath. No network or audio settings daemon is replaced.
- Bluetooth page: BlueZ power state, adapter power, discovery, device listing, pairing-agent activation and default-agent registration, pair/trust/connect/disconnect actions, action feedback, and privileged service enable/start through `pkexec`.
- Network page now scans nearby Wi-Fi networks and supports connecting to secured or open networks through a Redro password dialog.
- Limitations before device validation: Bluetooth pairing confirmation and passkey flows depend on the system BlueZ agent; audio controls depend on `wpctl` and `pactl`; application-specific mixer controls are not yet implemented.

## Responsive Control Center navigation

- The Qt Control Center switches from its desktop sidebar to a compact page selector below 760 px window width. The selector and desktop navigation share the same page routing.
- This improves narrow-window usability in source; visual verification at 360 px, 480 px and desktop widths remains part of the live-session review.


The owner-facing real-device checklist is maintained in `docs/HARDWARE_TEST_CHECKLIST.md`. It covers first login, Papirus/Redro appearance, RTL, compact Control Center navigation, Nemo, network, sound, storage and device checks. The Arch package workflow successfully built commit `a8de8a16` and uploaded artifact `redro-os-arch-x86_64`; the native Qt build succeeded for commit `893a867a`. These are build results, not a stable OS release or ISO.


## Boot menu and first-run welcome polish

- BIOS boot menu uses the Redro-branded Syslinux/vesamenu configuration.
- UEFI boot menu uses systemd-boot; this repository does not currently ship GRUB.
- Boot entry labels and timeout defaults were refined for a clearer Redro startup experience.
- First-run Welcome now applies the selected Arabic/English layout direction, uses a more compact responsive window size, and reduces the regional preview minimum height.
- Control Center branding is desktop-neutral rather than hard-coding XFCE, supporting the long-term option of additional desktop environments.
- These are configuration/source changes only; ISO generation remains disabled pending owner approval and device validation.


## Welcome desktop preferences

- First-run Welcome now lets users select Nemo or Thunar as the default directory handler.
- Users can choose Redro Papirus or upstream Papirus icon themes; dark/light variants are applied consistently.
- Wallpaper selection includes the Redro default and optional selected-region artwork, with a safe fallback to the bundled Redro wallpaper when region artwork is unavailable.
- Users can enable or disable the clock, calendar and system-monitor Conky widgets individually.
- Widget preferences are saved in the user's configuration and respected by the XFCE autostart launcher.
- Default MIME handling for folders is applied with xdg-mime.
- KDE is not installed or bundled; users who want another desktop environment can install it themselves.


### Expanded first-run defaults

- Welcome offers Nemo or Thunar as the folder handler, Firefox as the web browser, Mousepad as the plain-text editor, Redro Papirus or Papirus icons, and Redro/region-based wallpaper selection.
- Firefox and Mousepad are included in the live package set so the selected MIME defaults point to installed applications.
- Clock, calendar and system-monitor Conky widgets can be independently enabled or disabled. The new launcher reads `~/.config/redro-widgets.conf` before starting each widget.
- KDE is not bundled or installed by Redro; users may install another desktop environment themselves.
- Region wallpaper selection safely falls back to the bundled Redro wallpaper if the corresponding artwork is not present in the image.


## Upstream applications strategy

- Redro uses existing upstream desktop applications rather than creating replacements.
- Added to the ISO package selection: Wine, Bottles, LibreOffice Fresh, Pinta, Aisleriot, GNOME Chess, GNOME Mines and SuperTuxKart.
- Existing Conky widgets remain the widget engine; Redro only configures their appearance and startup preferences.
- Existing XFCE/GTK theme and Redro Papirus icon theme provide the shared visual identity wherever upstream applications support GTK theming and icon themes.
- Wine application windows may require per-prefix theme configuration and are not guaranteed to inherit the host GTK theme.
- The Games and Windows compatibility categories are surfaced in the Redro application catalog.
- These packages are requested for the Arch ISO profile; package availability and full ISO dependency resolution must be confirmed by the next ISO build, which remains disabled until approval.

## System update center

- Added a dedicated System Updates page to the native Qt Control Center with Arabic-first labels and English fallback.
- Uses `pacman-contrib` `checkupdates` for a non-installing package update scan and displays the returned package transaction candidates.
- Requires explicit confirmation before opening the fixed `pkexec pacman -Syu` operation in XFCE Terminal; pacman remains responsible for dependency resolution, signature verification, and its final transaction confirmation.
- Links directly to the Redro OS GitHub repository.
- Arch ISO package profile and Redro package dependencies now include `pacman-contrib`; Redro package runtime dependencies include `xfce4-terminal`.
- No dedicated signed Redro pacman repository is configured yet. Redro releases are linked through GitHub until package signing, hosting, and repository metadata publication are implemented.
- Build workflows are running for the update-center changes; real Arch session testing is still required.
