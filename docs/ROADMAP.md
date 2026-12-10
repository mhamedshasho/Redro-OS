# Redro OS Roadmap

## Phase 0 — Linux foundation
- [x] Arch Linux base and Archiso live profile.
- [x] BIOS and UEFI boot image generation in CI.
- [x] Unprivileged live user and automatic tty1 login.
- [x] Replace the WebKit desktop in the live image with native XFCE X11 packages and session startup.
- [ ] Boot the new XFCE image in BIOS and UEFI VMs and retain evidence.
- [ ] Validate keyboard, pointer, display modes, audio, Wi-Fi, and power handling.

## Phase 1 — Redro native desktop identity
- [ ] Create a Redro GTK theme based on a maintained GTK theme.
- [ ] Create or select a consistent Redro icon theme.
- [ ] Add Redro wallpaper and native XFCE panel layout.
- [ ] Configure Arabic locale and RTL defaults where applications support them.
- [ ] Configure application menu, pinned launchers, notifications, and power actions.
- [ ] Validate usability at 1024x768 and 1366x768.

## Phase 2 — Installation
- [ ] Verify Calamares availability, dependencies, and module compatibility in Arch repositories.
- [ ] Create a branded graphical installer with explicit disk review and confirmation.
- [ ] Test installation and first boot on disposable VM disks.
- [ ] Add safe recovery and install documentation.

## Phase 3 — Native system management
- [ ] Add signed package repository metadata and a graphical updater.
- [ ] Add transaction previews, changelogs, and update history.
- [ ] Add a narrowly scoped privileged package service with polkit authorization.
- [ ] Integrate read-only hardware inventory with trusted repository package matching.
- [ ] Add edition management only after the base desktop is stable.

## Phase 4 — Hardware and performance
- [ ] Test 2 GB, 4 GB, and 8 GB RAM configurations.
- [ ] Measure idle and workload memory, CPU, and boot time.
- [ ] Validate graphics, networking, audio, storage, suspend, and reboot.
- [ ] Publish only measured compatibility claims.

## Release rule
A successful ISO build proves that the image was assembled. It does not prove that the system boots or that the desktop works. Do not mark Redro stable until BIOS/UEFI boot, desktop, installer, hardware, and update gates have passed.
