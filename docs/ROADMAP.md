> **Release note (2026-12-11):** A public GitHub Release `v2026.1` currently contains an x86_64 ISO and SHA-256 sidecar. Publication is an artifact-availability fact, not evidence that the release-readiness gate has passed. Continue to treat boot, installer, hardware, native integration, and update validation as open until tested and documented.

# Redro OS Roadmap

## Phase 0 — Development freeze and architecture
- [x] Pause automatic ISO generation and release publishing.
- [x] Keep the existing Arch Linux foundation and restore XFCE as the live desktop.
- [x] Establish XFCE as the desktop environment; keep Qt 6 for the optional Redro control-center application.
- [ ] Remove WebKit from the production host build path.
- [ ] Keep the browser desktop as a non-production design reference only.

## Phase 1 — Native frontend
- [ ] Complete and test the optional native Qt 6 Redro control center in XFCE.
- [ ] Implement native application launcher and desktop-entry integration.
- [x] Implement native application search and launch feedback.
- [ ] Add app categories and favorites.
- [x] Add baseline XFCE appearance, font, cursor, workspace, compositor, desktop-icon, and session defaults.
- [x] Add persistent Redro Dark/Light presets to the Qt control center and apply matching GTK themes through xfconf.
- [x] Add native XFCE panel preferences to the settings shortcuts.
- [ ] Build Redro-native settings surfaces with clear loading, empty, error, and confirmation states.
- [x] Detect Arabic locale and apply RTL layout direction.
- [ ] Complete Arabic translations and verify English LTR / Arabic RTL screen-by-screen.
- [ ] Apply Redro charcoal/black and red design tokens, with accessible contrast.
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

## Phase 5 — Testing ISO and validation
- [x] Add an explicit opt-in Archiso testing workflow on `work/iso-testing-readiness`.
- [x] Add a dependent QEMU smoke-test job for legacy BIOS and UEFI boots, including checksum verification and retained boot evidence.
- [x] Keep testing builds artifact-only; do not publish GitHub Releases automatically.
- [x] Build the native Redro package from the selected branch and stage it in a temporary CI-only local package repository.
- [x] Include Nemo as the default file manager and Papirus-Dark as the live icon theme.
- [x] Add a VM test guide covering checksum verification, UEFI, legacy BIOS, and live-session checks.
- [ ] Run the workflow and produce a successful testing ISO artifact.
- [ ] Boot the artifact in UEFI and legacy BIOS virtual machines.
- [ ] Verify XFCE, Nemo, Papirus, Redro Control Center, network, audio, and hardware scan at runtime.
- [ ] Complete a graphical installer before testing installation to a disposable VM disk.
- [ ] Complete frontend/backend, security, accessibility, update, and hardware gates before any stable release.

## Release rule

Opt-in testing ISOs may be generated as non-release artifacts for validation. No stable ISO is published while the frontend/backend, installer, security, update, and hardware gates are open. A successful compile does not prove runtime correctness.
