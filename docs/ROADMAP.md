# Redro OS Roadmap

## Phase 0 — Development freeze and architecture
- [x] Pause automatic ISO generation and release publishing.
- [x] Keep the existing Arch Linux foundation and restore XFCE as the live desktop.
- [x] Establish XFCE as the desktop environment; keep Qt 6 for the optional Redro control-center application.
- [ ] Remove WebKit from the production host build path.
- [ ] Keep the browser desktop as a non-production design reference only.

## Phase 1 — Native frontend
- [x] Stage Nemo as the default XFCE file manager using preferred-application and XDG MIME defaults.
- [x] Stage Redro-Papirus-Dark and Redro-Papirus overlays inheriting the upstream Papirus themes.
- [x] Configure a Redro-branded XFCE panel with Whisker menu, task list, system tray, and 24-hour clock.
- [x] Stage the supplied Redro start-button logo in the hicolor icon theme during live-profile preparation.
- [ ] Verify Nemo, Papirus package resolution, folder associations, removable media, Whisker panel behavior, start-button logo rendering, and icon rendering in a real XFCE session.
- [x] Implement the first-run native Qt 6 welcome wizard and regional artwork selection.
- [ ] Complete and validate the optional native Qt 6 Redro control center in XFCE, including small-screen navigation, accessibility and RTL.
- [ ] Implement native application launcher and desktop-entry integration.
- [x] Implement native application search across names and descriptions, themed icons, and launch feedback.
- [x] Add heuristic app categories, persistent favorites, details and launch actions.
- [x] Add baseline XFCE appearance, font, cursor, workspace, compositor, desktop-icon, and session defaults.
- [x] Add persistent Redro Dark/Light presets to the Qt control center and apply matching GTK themes through xfconf.
- [x] Add native XFCE panel preferences to the settings shortcuts.
- [x] Build Redro-native NetworkManager and PipeWire/WirePlumber control surfaces for saved network profiles, Wi-Fi radio, audio devices, volume and mute.
- [x] Add compact-width page selector to replace the sidebar on narrow Control Center windows.
- [ ] Add first-time Wi-Fi onboarding/password flow, Bluetooth controls, per-application audio mixer, and richer loading/error/confirmation states.
- [x] Detect Arabic locale and apply RTL layout direction.
- [ ] Complete Arabic translations and verify English LTR / Arabic RTL screen-by-screen; source-level translations are partial and still require live review.
- [x] Add a first-run bilingual welcome wizard with Syrian governorate descriptions and image previews.
- [x] Use Aleppo as the default region and fallback when a selected region has no supplied artwork.
- [x] Add Redro Dark (charcoal/black + red) and Redro Light (white + red) welcome choices with Papirus icon variants.
- [x] Autostart the welcome wizard on first XFCE login and provide a launcher to reopen it.
- [ ] Owner's real-device validation of regional wallpaper changes, GTK accents, Papirus variants, and wizard persistence in XFCE.
- [x] Apply Redro charcoal/black and red design tokens, with accessible contrast.
- [x] Add Windows 7-inspired Conky clock, calendar, and system-monitor widgets.
- [x] Split gadgets into separate normal windows so they can be moved and managed independently.
- [x] Add a native Qt 6 widget manager for enabling/disabling gadget autostart.
- [ ] Validate keyboard navigation, scaling, small-screen layout, and modest-hardware performance in a live XFCE session.

## Phase 2 — Backend foundation
- [x] Rust protocol validator foundation.
- [x] Native application discovery and launch foundation.
- [x] Basic system status snapshot.
- [x] Document the versioned protocol v1 request envelope, methods, validation limits, and C ABI error codes. (Response schemas remain open.)
- [x] Add Rust tests for malformed JSON, unknown methods, invalid IDs, invalid parameter shapes, extra parameters, and invalid desktop-entry identifiers.
- [ ] Add permission-failure and unavailable-system-data tests when those service paths exist.
- [ ] Add structured, privacy-conscious logging.
- [ ] Define a safe backend service lifecycle and frontend reconnection behavior.
- [ ] Keep privileged operations outside the unprivileged bridge.

## Phase 3 — Frontend/backend integration
- [ ] Connect the native Qt frontend directly to the backend without WebKit or browser runtime.
- [ ] Verify app listing, search, launch, system status, and error handling end-to-end.
- [ ] Test restart/reconnect behavior and service failures.
- [ ] Review security boundaries and user confirmations.
- [ ] Run automated build and integration tests on every relevant change.

## Phase 4 — System management
- [x] Add an initial native Update Center with independent status checks for Arch, configured Flatpak remotes, optional configured Snap, existing AUR helpers, AppImage publisher-managed updates, and the Redro release channel.
- [x] Document package-source trust boundaries and distinguish native signed repositories, community build recipes, optional remotes, portable applications, and container-managed packages in `docs/LINUX_PACKAGE_SUPPORT.md`.
- [x] Define production repository signing, offline key custody, client bootstrap, rotation/revocation, and publication gates in `docs/SIGNED_REPOSITORY_OPERATIONS.md`.
- [ ] Configure and operate a signed Redro binary repository with key management, rotation/revocation, and verified client trust.
- [ ] Add a narrow privileged transaction service with polkit authorization; do not expose arbitrary shell commands or package-manager flags.
- [ ] Complete transaction previews, per-source changelogs/history, download and disk-space preflight, progress reporting, and failure recovery.
- [ ] Validate interrupted transactions, invalid signatures, active package locks, insufficient disk space, unreachable mirrors, and power interruption in disposable VMs.
- [ ] Add installer and recovery design only after frontend/backend foundations are stable.

## Phase 4.5 — Optional Windows compatibility
- [ ] Keep Wine and its dependencies optional so the base ISO remains lean.
- [ ] Verify multilib repository configuration and 32-bit dependency resolution in a clean Arch build environment.
- [ ] Package Wine and Winetricks as an opt-in compatibility group; evaluate Bottles as an optional GUI manager.
- [ ] Use isolated per-application Wine prefixes and explicit user approval for runtime components.
- [ ] Test representative applications and document exact versions, graphics paths, limitations, and results.
- [ ] Keep DXVK/VKD3D-Proton optional and enable them only when Vulkan hardware and drivers are suitable.

## Phase 5 — ISO readiness (locked)
- [ ] Complete native frontend and backend completion gate.
- [ ] Complete integration, security, accessibility, and runtime verification.
- [ ] Obtain explicit project-owner approval to resume ISO builds.
- [ ] Only then test BIOS/UEFI boot and installer flows.

## Release rule

No ISO is generated or published while the frontend/backend completion gate is open. A successful compile does not prove runtime correctness. Do not mark Redro stable until native desktop, backend integration, installer, hardware, and update gates have passed.
