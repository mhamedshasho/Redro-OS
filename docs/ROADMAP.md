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
- [x] Include BIOS Syslinux and UEFI systemd-boot live boot entries.
- [x] Include XFCE, NetworkManager, PipeWire, firmware, Mesa, and ZRAM.
- [x] Include a read-only hardware inventory command.
- [x] Build the native Qt 6 Control Center as the `redro-os` Pacman package from the exact ISO source commit.
- [x] Configure CI to upload ISO artifacts and publish versioned GitHub Releases from `release/*` branches.
- [x] Set calendar-year ISO versioning with a continuous sequence: `2026.1`, `2026.2`, and `2027.7` if the seventh release occurs in 2027. The sequence number never resets at New Year.
- [x] Produce an earlier successful ISO artifact.
- [ ] Build and verify the current Calamares-enabled 2026.1 ISO release.
- [ ] Owner boots the image in a virtual machine and records the result.
- [x] Include guest integration packages for VirtualBox, QEMU/KVM, SPICE, and VMware.
- [x] Gate guest services by detected virtualization platform.
- [x] Include AccountsService and configure LightDM to show existing user accounts.
- [ ] Record graphics, display, input, network, audio, widgets, Control Center, installer launch, and shutdown results.
- [ ] Validate VirtualBox, VMware, and QEMU/KVM guest display resizing, pointer integration, network, audio, and shutdown.
- [ ] Fix issues discovered during the first live test.

## Phase 2 — Stabilize the live desktop
- [x] Add Redro GTK 3/4 dark styling and red accent tokens.
- [x] Polish Redro Control Center dark/light visual styling.
- [x] Add a Redro-branded LightDM greeter configuration.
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
- [ ] Add transaction previews, changelogs, and update history.
- [ ] Design a narrowly scoped privileged service with authorization.
- [ ] Design updater rollback and recovery.

## Phase 5 — Package updates without ISO downloads
- [x] Version the Redro package independently of the ISO.
- [x] Publish a rolling GitHub-hosted testing package repository.
- [x] Publish machine-readable update metadata with package version, archive size, SHA-256, and source commit.
- [x] Install the same-commit `redro-os` package into the ISO through Pacman and verify its local package database record.
- [x] Configure the installed-system pacman repository definition.
- [x] Verify package installation and required installed files in CI.
- [ ] Add package/database signing and trusted-key provisioning.
- [x] Integrate the Redro repository configuration and managed package into the installed system image.
- [ ] Verify `sudo pacman -Syu` on a completed VM installation.
- [ ] Add graphical update UI, changelogs, progress, and transaction history.
- [ ] Add disk-space preflight and conservative package-cache management.
- [ ] Add recovery/rollback strategy and test interrupted updates.

## Phase 6 — Graphical installer and installed-system experience
- [x] Pin Calamares source version and checksum in the ISO build.
- [x] Add Redro branding, installer launcher, and guided ext4 partition defaults.
- [x] Configure UEFI/GRUB, LightDM, user creation, and target cleanup.
- [ ] Verify Calamares package and settings inside the final ISO.
- [x] Keep the Calamares user-creation page in the installation sequence with wheel-group membership and no automatic login.
- [ ] Add and validate a Redro-branded Plymouth boot splash with a red progress bar and changing boot-stage status.
- [ ] Verify the greeter selects the most recently used account and displays all eligible local accounts.
- [ ] Open the installer and inspect every page in a disposable VM.
- [ ] Complete a UEFI installation to a disposable virtual disk.
- [ ] Verify the installed VM boots after detaching the ISO.
- [ ] Verify non-root login, LightDM, networking, graphics, and audio.
- [ ] Verify live-only autologin, Polkit rule, and initramfs settings are removed from the installed system.
- [ ] Validate legacy BIOS installation separately before advertising it.
- [ ] Document supported installation modes and recovery steps.

## Release rule

The current 2026.1 image is an experimental release. A successful image build does not prove runtime boot compatibility or installation readiness. Do not call Redro stable until VM installation, first boot, recovery, update security, accessibility, and hardware gates are completed.
