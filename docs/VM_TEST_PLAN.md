# Redro OS Virtual Machine Test Plan

## Purpose
VM testing is required before physical-device testing. CI can prove that packages and an ISO were produced; it cannot prove that the ISO boots or that the desktop works.

## Current desktop target
The live image is being migrated to a native XFCE X11 session:
- Xorg started by `startx`.
- XFCE started by `startxfce4` inside a D-Bus session.
- Window manager: xfwm4.
- Default file manager: Nemo, with the `inode/directory` MIME association set in the live user's profile.
- Icon theme: Papirus-Dark; verify icon rendering and fallback behavior.
- Panel and application menu: xfce4-panel and xfce4-appfinder.
- File manager: Nemo.
- Terminal: XFCE Terminal.

The old HTML/WebKit prototype is not the live desktop and is not an acceptable desktop test target.

## Boot test configuration
- Memory: 4096 MB.
- CPUs: 2.
- Firmware: test UEFI and legacy BIOS separately.
- Display: QEMU standard VGA or virtio-vga.
- Network: NAT.
- Boot the ISO as a live system; do not install to a real disk.

## Gate A — Native live desktop
- [ ] ISO reaches the live session in UEFI.
- [ ] ISO reaches the live session in legacy BIOS.
- [ ] Automatic login creates and uses the unprivileged `redro` account.
- [ ] Xorg starts successfully on tty1.
- [ ] XFCE session starts without WebKitGTK or `redro-host`.
- [ ] xfwm4 manages windows and keyboard shortcuts.
- [ ] xfce4-panel and application menu respond.
- [ ] Nemo opens and browses the actual live filesystem.
- [ ] XFCE Terminal opens a real shell.
- [ ] Redro Control Center (`redro-shell`) opens from the XFCE application menu.
- [ ] Redro Overview reports sensible values or clear unavailable states.
- [ ] Redro Applications search lists installed desktop entries and launches a harmless application.
- [ ] Papirus-Dark icons render in the panel, file manager, and application menu.
- [ ] NetworkManager applet reports network state.
- [ ] Audio devices are visible to PipeWire / WirePlumber where supported.
- [ ] Reboot and shutdown actions work safely.

## Gate B — Hardware
- [ ] Graphics acceleration or a usable fallback display works.
- [ ] Keyboard and pointer work.
- [ ] Wi-Fi and Ethernet are detected.
- [ ] Audio output and input are detected.
- [ ] Storage devices are listed correctly.
- [ ] Hardware inventory report is read-only.

## Gate C — Memory and responsiveness
Run at 2 GB, 4 GB, and 8 GB:
1. Boot and wait for the desktop to settle.
2. Record idle RAM and zram status.
3. Open Nemo, Terminal, settings, and several windows.
4. Launch a browser only if installed.
5. Close applications and observe memory recovery.

Record idle/peak RAM, zram use, CPU load, UI stalls, and application failures. Do not claim 2 GB compatibility until repeated tests pass.

## Gate D — Installer
This gate is blocked until a graphical installer is integrated.
- [ ] Install to a disposable virtual disk.
- [ ] Complete first boot with ISO detached.
- [ ] Verify normal user, network, audio, graphics, and storage.
- [ ] Reboot and confirm persistence.

## Test report
| Field | Result |
|---|---|
| Date / tester | |
| VM platform/version | |
| ISO filename / SHA-256 | |
| RAM / vCPU | |
| Firmware | |
| Native desktop boot | Pass / Fail / Blocked |
| Xorg / XFCE logs | |
| Keyboard / pointer | |
| Network / audio | |
| Issues and logs | |

## Release criteria
A CI build is not a VM test result. Record the ISO checksum, VM configuration, logs, screenshots, and observed result before marking a gate passed.
