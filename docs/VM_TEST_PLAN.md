# Redro OS Virtual Machine Test Plan

## Purpose

This plan records owner-run VM checks before physical-device testing. GitHub Actions are intentionally limited to build, package, and website deployment work; they do not run tests or boot virtual machines. A successful package or ISO build is not runtime acceptance.

## Current live-system target

- Architecture: x86_64 Arch Linux live image built with Archiso.
- Display server: Xorg on X11.
- Desktop session: KDE Plasma, started through the configured live-session startup.
- Window manager and panel: KWin and KDE-panel.
- File manager: Dolphin (not Dolphin).
- Native settings application: Qt 6 Redro Control Center.
- Widgets: native Qt clock, calendar, and system monitor.
- Networking: NetworkManager.
- Audio: PipeWire / WirePlumber.
- Installer: Archinstall's interactive TUI launched from the Redro installer shortcut, followed by the Redro post-install wrapper. This is not a graphical installer.
- The HTML/CSS/JavaScript desktop is a browser preview only; it is not the installed or live desktop shell.

## Safe VM configuration

- Use a disposable VM and disposable virtual disk only.
- Memory baseline: 4 GiB; repeat at 2 GiB and 8 GiB for performance characterization.
- CPUs: 2.
- Firmware: test UEFI and legacy BIOS separately.
- Display: QEMU standard VGA or virtio-vga.
- Network: NAT.
- Keep snapshots before installer, update, and recovery experiments.
- Never point destructive installer or recovery experiments at a physical disk.

## Gate A — Boot and live session

- [ ] ISO reaches the live session in UEFI.
- [ ] ISO reaches the live session in legacy BIOS.
- [ ] Live user is unprivileged and automatic login succeeds.
- [ ] Xorg and KDE Plasma start without a black screen or fallback to an unusable TTY.
- [ ] KWin manages windows, focus, shortcuts, minimize, maximize, and close.
- [ ] KDE Plasma panel, Redro Start menu, task list, tray, clock, and workspace pager respond.
- [ ] Dolphin opens from the panel, desktop folders, and file-open actions.
- [ ] KDE Plasma Terminal opens a real shell.
- [ ] Redro Control Center opens independently of the KDE Plasma session.
- [ ] Live-user provisioning copies the complete `/etc/skel` defaults, including KDE Plasma panel, themes, wallpaper, widgets, and autostart entries.
- [ ] Live desktop contains the Install Redro OS shortcut; its terminal launcher opens the Archinstall TUI.
- [ ] Welcome screen appears on first login and can be reopened from Applications.
- [ ] Redro Dark/Light theme and Papirus icon selection apply correctly.
- [ ] Regional wallpaper selection offers Syrian governorates and an outside-Syria default.
- [ ] Redro Start icon is used by the panel menu, Control Center launcher, and Welcome application entry.
- [ ] Native widgets appear, can be hidden/shown, can be dragged, and do not block normal windows.
- [ ] Shutdown and reboot complete without hanging.

## Gate B — Desktop workflows

- [ ] Control Center Overview reports available system information without freezing.
- [ ] Searchable System Settings opens the correct native KDE Plasma tool for each implemented action.
- [ ] Missing tools or services produce a clear unavailable message rather than a fake success.
- [ ] Software Update Center distinguishes available updates, no updates, and repository errors.
- [ ] Update action asks for explicit approval and opens the package transaction visibly.
- [ ] Desktop Recovery can restart panel/window-manager/desktop components without logging out.
- [ ] Control Center can be reopened after its process is closed.
- [ ] Widget positions remain stable after moving, toggling, and logging out/in.
- [ ] Imported widget configuration is treated as trusted input only.
- [ ] Dolphin copy, move, rename, delete, archive, removable-media, and Arabic filename workflows work.

## Gate C — Hardware and peripherals

- [ ] Graphics acceleration works where supported; fallback rendering remains usable.
- [ ] Keyboard, pointer, and display resolution work at the VM's initial resolution.
- [ ] Resizing the VM display does not leave panels or windows inaccessible.
- [ ] NetworkManager starts and connects through the VM NAT adapter.
- [ ] Disconnect/reconnect restores network state.
- [ ] PipeWire/WirePlumber starts; volume, mute, and available output selection work.
- [ ] Storage devices and USB passthrough are detected where the VM supports them.
- [ ] Read-only hardware inventory completes and reports devices without changing them.
- [ ] Suspend/resume is recorded as not applicable when the VM does not expose it.

## Gate D — Installer and installed-system first boot

The current installer is Archinstall's TUI, not Calamares. Run this gate only against a disposable virtual disk.

- [ ] Installer shortcut is visible on the live desktop and in the application menu.
- [ ] Archinstall starts from the Redro launcher without manual terminal commands.
- [ ] Cancelling Archinstall does not start Redro post-install changes.
- [ ] Complete installation to the disposable virtual disk.
- [ ] Verify whether the target remains mounted at /mnt after Archinstall returns.
- [ ] Redro post-install wrapper installs the bundled Redro package and enables required services.
- [ ] Redro defaults are copied without overwriting existing user files.
- [ ] GRUB theme is applied only when GRUB is installed and selected.
- [ ] Remove the ISO and boot the installed system.
- [ ] First-login Welcome, Dolphin, panel, wallpaper, themes, widgets, networking, and audio work.
- [ ] Reboot and confirm settings and user files persist.

## Gate E — Update and recovery

- [ ] Capture a VM snapshot before package updates.
- [ ] Verify updater preflight behavior with a clean package database and network.
- [ ] Verify package-manager lock detection without deleting or modifying the lock.
- [ ] Test network interruption and failed transaction recovery only in the disposable VM.
- [ ] Confirm the system remains bootable and user files remain intact.
- [ ] Verify documented boot-repair steps against a snapshot, without touching host disks.

## Gate F — Resource and responsiveness characterization

Repeat at 2 GiB, 4 GiB, and 8 GiB:

1. Boot and wait for the desktop to settle.
2. Record idle RAM, CPU, zram, and time to usable desktop.
3. Open Dolphin, Terminal, Control Center, settings tools, and several windows.
4. Open the browser and office applications only when available in the tested image.
5. Exercise widgets and switch Control Center pages.
6. Close applications and observe memory recovery and desktop responsiveness.

Record idle/peak RAM, CPU load, zram use, startup time, UI stalls, and application failures. Do not publish a minimum-RAM claim until repeated runs pass.

## Test evidence

| Field | Result |
|---|---|
| Test date / tester | |
| ISO filename / SHA-256 | |
| Commit SHA | |
| VM platform/version | |
| RAM / vCPU | |
| Firmware (UEFI/BIOS) | |
| Display adapter / resolution | |
| Live desktop | PASS / FAIL / NOT RUN |
| Dolphin / Control Center / Welcome | PASS / FAIL / NOT RUN |
| Network / audio | PASS / FAIL / NOT RUN |
| Installer / installed first boot | PASS / FAIL / NOT RUN |
| Update / recovery | PASS / FAIL / NOT RUN |
| Logs / screenshots | |

Record PASS only after observing the behavior on the named ISO and commit. Keep build evidence, VM evidence, and physical-hardware evidence separate.

## Release criteria

A successful build is not a boot test, installation test, or hardware test. Any Critical release gate that is FAIL, BLOCKED, or NOT RUN prevents a stable-release claim.