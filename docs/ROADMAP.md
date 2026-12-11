# Redro OS Roadmap

## Phase 0 — Architecture and release safety
- [x] Keep the Arch Linux foundation.
- [x] Establish XFCE as the actual desktop environment.
- [x] Keep the Redro Control Center native in Qt 6.
- [x] Keep the browser desktop as a non-production design reference only.
- [x] Keep the ISO workflow disabled pending explicit owner approval.
- [ ] Remove or archive the unbuilt legacy GTK host source after confirming no remaining references.

## Phase 1 — XFCE desktop and native frontend
- [x] Commit a default XFCE panel profile with application menu, launchers, task/window list, workspace switcher, status area, audio indicator, and clock.
- [x] Add structural panel configuration validation to CI.
- [ ] Pass the headless XFCE session smoke test and verify the panel in a physical XFCE session.
- [x] Add baseline XFCE appearance, font, cursor, workspace, compositor, desktop-icon, and session defaults.
- [x] Add persistent Redro Dark/Light presets to the Qt control center and apply matching GTK themes through xfconf.
- [x] Add native XFCE settings shortcuts.
- [x] Add Windows 7-inspired Conky clock, calendar, and system-monitor widgets.
- [x] Split gadgets into separate normal windows so they can be moved and managed independently.
- [x] Add a native Qt 6 widget manager for enabling/disabling gadget autostart.
- [x] Implement native application discovery, search, and launch feedback.
- [x] Add theme-icon resolution, search by application name or desktop ID, catalog refresh, keyboard activation, and explicit empty states.
- [x] Add native CTest coverage for desktop-entry identifier validation.
- [ ] Add app categories and favorites.
- [ ] Complete Arabic translations and verify English LTR / Arabic RTL screen-by-screen.
- [ ] Apply and verify Redro charcoal/black and red design tokens with accessible contrast.
- [ ] Validate keyboard navigation, scaling, small-screen layout, and modest-hardware performance in a live XFCE session.

## Phase 2 — Backend foundation
- [x] Rust protocol validator foundation.
- [x] Native application discovery and launch foundation.
- [x] Basic read-only system status snapshot.
- [x] Document the versioned protocol v1 request envelope, methods, validation limits, and C ABI error codes.
- [x] Add Rust tests for malformed JSON, unknown methods, invalid IDs, invalid parameter shapes, extra parameters, and invalid desktop-entry identifiers.
- [ ] Freeze success and error response schemas.
- [ ] Add a safe local IPC service and lifecycle.
- [ ] Add structured, privacy-conscious logging.
- [ ] Add permission-failure and unavailable-system-data tests.
- [ ] Keep privileged operations outside the unprivileged bridge.

## Phase 3 — Frontend/backend integration
- [ ] Connect the native Qt frontend to the Rust service using local IPC.
- [ ] Verify app listing, search, launch, system status, and error handling end-to-end.
- [ ] Test restart/reconnect behavior, request timeouts, and service failures.
- [ ] Review security boundaries and user confirmations.
- [ ] Run automated build and integration tests on every relevant change.

## Phase 4 — System management
- [ ] Add useful in-app audio output controls and device selection.
- [ ] Add useful network status and connection-management surfaces.
- [ ] Design signed package metadata and update workflow.
- [ ] Add transaction previews, changelogs, and update history.
- [ ] Design a narrowly scoped privileged package service with polkit authorization.
- [ ] Add installer and recovery design only after frontend/backend foundations are stable.

## Phase 5 — ISO readiness (locked)
- [ ] Complete native frontend and backend completion gate.
- [ ] Complete integration, security, accessibility, and runtime verification.
- [ ] Obtain explicit project-owner approval to resume ISO builds.
- [ ] Only then test BIOS/UEFI boot and installer flows.

## Release rule

No ISO is generated or published while the frontend/backend completion gate is open. A successful compile does not prove runtime correctness. Do not mark Redro stable until native desktop, backend integration, installer, hardware, and update gates have passed.
