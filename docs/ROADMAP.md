> **Release note (2026-12-12):** Redro OS 2026.5 Development x86_64 ISO built successfully on GitHub Actions. Its 2.56 GB artifact is available from the workflow run; the publisher now splits oversized ISO assets into verified parts for GitHub Releases. Publication and build success are not evidence that the release-readiness gate has passed. Boot, installer, hardware, native integration, and update validation remain open.

# Redro OS Roadmap

## Phase 0 — Development freeze and architecture
- [x] Pause stable ISO release publishing; development ISO builds are allowed for owner evaluation.
- [x] Keep the existing Arch Linux foundation and restore KDE Plasma as the live desktop.
- [x] Establish KDE Plasma as the desktop environment; keep Qt 6 for the optional Redro control-center application.
- [ ] Remove WebKit from the production host build path.
- [ ] Keep the browser desktop as a non-production design reference only.

## Phase 1 — Native frontend
- [ ] Deliver the Windows-Settings-style Redro System Control experience described in [CONTROL_CENTER_PARITY.md](CONTROL_CENTER_PARITY.md), with searchable categories and real native settings actions.
- [ ] Add System, Bluetooth & devices, Network & internet, Personalization, Apps, Accounts, Time & language, Gaming, Accessibility, and Privacy & security categories with honest hardware/service availability states.
- [ ] Complete and test the optional native Qt 6 Redro control center in KDE Plasma.
- [ ] Implement native application launcher and desktop-entry integration.
- [x] Implement native application search and launch feedback.
- [x] Add app categories, persistent favorites, and pin/unpin controls.
- [x] Add baseline KDE Plasma appearance, font, cursor, workspace, compositor, desktop-icon, and session defaults.
- [x] Add persistent Redro Dark/Light presets, native KDE color schemes, and matching GTK 3/4 theme preferences.
- [x] Add native KDE Plasma panel preferences to the settings shortcuts.
- [ ] Build Redro-native settings surfaces with clear loading, empty, error, and confirmation states.
- [x] Add a Personalization wallpaper gallery for installed Redro/KDE wallpapers and custom image selection.
- [x] Detect Arabic locale and apply RTL layout direction.
- [ ] Complete Arabic translations and verify English LTR / Arabic RTL screen-by-screen.
- [ ] Apply Redro charcoal/black and red design tokens, with accessible contrast.
- [x] Add Windows 7-inspired native Qt clock, calendar, and system-monitor widgets.
- [x] Split gadgets into separate normal windows so they can be moved and managed independently.
- [x] Add a native Qt 6 widget manager for enabling/disabling gadget autostart.
- [ ] Validate keyboard navigation, scaling, small-screen layout, and modest-hardware performance in a live KDE Plasma session.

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
- [ ] Design a signed package metadata and update workflow.
- [ ] Add transaction previews, changelogs, and update history.
- [ ] Design a narrowly scoped privileged package service with polkit authorization.
- [ ] Add installer and recovery design only after frontend/backend foundations are stable.

## Phase 4.5 — Optional Windows compatibility
- [ ] Keep Wine and its dependencies optional so the base ISO remains lean.
- [ ] Verify multilib repository configuration and 32-bit dependency resolution in a clean Arch build environment.
- [ ] Package Wine and Winetricks as an opt-in compatibility group; evaluate Bottles as an optional GUI manager.
- [ ] Use isolated per-application Wine prefixes and explicit user approval for runtime components.
- [ ] Test representative applications and document exact versions, graphics paths, limitations, and results.
- [ ] Keep DXVK/VKD3D-Proton optional and enable them only when Vulkan hardware and drivers are suitable.

## Phase 5 — Development ISO and release readiness
- [x] Restore a build-only workflow for experimental owner-evaluation ISO artifacts.
- [x] Produce Redro OS 2026.5 Development x86_64 ISO artifact from main; split-asset release publication is being finalized.
- [ ] Complete native frontend/backend integration before declaring a stable release.
- [ ] Project owner evaluates BIOS/UEFI boot, live desktop, hardware, and installer behavior.
- [ ] Resolve owner-reported blockers and publish release metadata for the exact artifact.

## Release rule

Experimental development ISOs may be built for owner evaluation while the frontend/backend gate is open. Do not publish an experimental artifact as stable. A successful build does not prove runtime correctness; stable status still requires completed native integration and owner-reported real-world acceptance.
