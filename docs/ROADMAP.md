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
- [ ] Add native app categories, search, favorites, and launch feedback.
- [x] Add baseline XFCE appearance, font, cursor, workspace, compositor, desktop-icon, and session defaults.
- [x] Add persistent Redro Dark/Light presets to the Qt control center and apply matching GTK themes through xfconf.
- [x] Add native XFCE panel preferences to the settings shortcuts.
- [ ] Build Redro-native settings surfaces with clear loading, empty, error, and confirmation states.
- [ ] Implement Arabic RTL and English LTR layouts.
- [ ] Apply Redro charcoal/black and red design tokens, with accessible contrast.
- [x] Add Windows 7-inspired Conky clock, calendar, and system-monitor widgets.
- [x] Split gadgets into separate normal windows so they can be moved and managed independently.
- [x] Add a native Qt 6 widget manager for enabling/disabling gadget autostart.
- [ ] Validate keyboard navigation, scaling, and modest-hardware performance.

## Phase 2 — Backend foundation
- [x] Rust protocol validator foundation.
- [x] Native application discovery and launch foundation.
- [x] Basic system status snapshot.
- [ ] Freeze versioned API request and response schemas.
- [ ] Add complete tests for malformed messages, unknown methods, permission failures, and unavailable system data.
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

## Phase 5 — ISO readiness (locked)
- [ ] Complete native frontend and backend completion gate.
- [ ] Complete integration, security, accessibility, and runtime verification.
- [ ] Obtain explicit project-owner approval to resume ISO builds.
- [ ] Only then test BIOS/UEFI boot and installer flows.

## Release rule

No ISO is generated or published while the frontend/backend completion gate is open. A successful compile does not prove runtime correctness. Do not mark Redro stable until native desktop, backend integration, installer, hardware, and update gates have passed.
