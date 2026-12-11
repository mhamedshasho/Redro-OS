# Redro OS Roadmap

## Phase 0 — Architecture and desktop foundation
- [x] Keep the Arch Linux foundation.
- [x] Establish XFCE as the actual desktop environment.
- [x] Keep the Redro Control Center native in Qt 6.
- [x] Keep the browser desktop as a non-production design reference.
- [x] Commit the Redro XFCE panel and session defaults.
- [x] Add the native Qt Control Center build to the ISO image workflow.

## Phase 1 — First live ISO
- [x] Define the x86_64 Archiso profile.
- [x] Include BIOS Syslinux and UEFI systemd-boot boot entries.
- [x] Include XFCE, NetworkManager, PipeWire, firmware, Mesa, and ZRAM.
- [x] Include a read-only hardware inventory command.
- [x] Build the native Qt 6 Control Center from the current commit during ISO creation.
- [x] Configure CI to upload an ISO artifact without publishing a release.
- [x] Document the first live test procedure and hardware report.
- [ ] Produce the first successful ISO artifact.
- [ ] Owner boots the image on real hardware.
- [ ] Record graphics, display, input, network, audio, widgets, Control Center, and shutdown results.
- [ ] Fix issues discovered during the first live test.

## Phase 2 — Stabilize the live desktop
- [ ] Verify XFCE login, panel, applications menu, launchers, workspaces, tray, and clock.
- [ ] Verify Conky widgets and startup settings.
- [ ] Verify Redro Control Center pages and application launch behavior.
- [ ] Complete Arabic translations and review RTL layout.
- [ ] Verify low-resolution and scaling behavior.
- [ ] Measure idle and working memory use and document practical requirements.
- [ ] Expand the hardware compatibility matrix using observed test results.

## Phase 3 — Backend integration
- [x] Rust protocol validator foundation.
- [x] Document protocol v1 request envelope and validation limits.
- [ ] Freeze success and error response schemas.
- [ ] Implement a safe local IPC service and lifecycle.
- [ ] Connect Qt to the Rust service.
- [ ] Test restart/reconnect behavior and error handling.
- [ ] Keep privileged operations outside the unprivileged bridge.

## Phase 4 — System management
- [ ] Add in-app audio output controls and device selection.
- [ ] Add in-app network status and connection management.
- [ ] Design signed package metadata and update workflow.
- [ ] Add transaction previews, changelogs, and update history.
- [ ] Design a narrowly scoped privileged service with authorization.
- [ ] Design updater rollback and recovery.

## Phase 5 — Package updates without ISO downloads\n- [x] Version the Redro package independently of the ISO.\n- [x] Publish a rolling testing package repository through GitHub Releases.\n- [x] Configure the installed-system pacman repository definition.\n- [ ] Add package/database signing and trusted-key provisioning.\n- [ ] Integrate package installation and repository setup into the installer.\n- [ ] Add graphical update UI, changelogs, progress, and transaction history.\n- [ ] Add recovery/rollback strategy and test interrupted updates.\n\n## Phase 6 — Installer and installed-system experience
- [ ] Select and integrate a graphical installer.
- [ ] Test installation only in a disposable virtual machine.
- [ ] Verify first boot after installation and persistence.
- [ ] Document supported installation modes and recovery steps.

## Release rule

The first ISO is an experimental live testing image. A successful image build does not prove hardware compatibility or installation readiness. Do not call Redro stable until runtime, installer, recovery, update, accessibility, and hardware gates are completed.
