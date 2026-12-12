# Redro OS — Live and Installation Validation Checklist

Use this checklist for the project owner's controlled test session. CI compilation is not a substitute for testing the desktop on hardware. Do not use a disk containing irreplaceable data as an installation test target.

## Before testing

- [ ] Record the exact ISO filename, commit SHA, and SHA-256.
- [ ] Record machine model, CPU, RAM, GPU, Wi-Fi adapter, audio chipset, storage controller, and display resolution.
- [ ] Keep a known-good recovery medium available.
- [ ] Verify backups before any disk operation.
- [ ] Prefer a separate empty test drive for installation validation.
- [ ] Do not select or modify the machine's normal system disk during an initial test.

## Live desktop and first login

- [ ] BIOS boot reaches the Redro live desktop.
- [ ] UEFI boot reaches the Redro live desktop.
- [ ] Redro Welcome appears on first login.
- [ ] Welcome does not repeatedly appear after it is dismissed.
- [ ] Redro wallpaper is actually applied at the current display resolution.
- [ ] Redro Dark and Redro Light both change GTK appearance and Papirus icon theme.
- [ ] Dolphin opens as the default file manager.
- [ ] KDE Plasma panel has the expected Redro layout and working plugins.
- [ ] Control Center opens and shows plausible system information.
- [ ] Control Center theme and update actions open correctly.
- [ ] Arabic RTL and English LTR are reviewed.
- [ ] Check 360 px, 480 px, 760 px, and desktop window widths where possible.

## Widgets

- [ ] Clock, calendar, and system monitor appear at login.
- [ ] Each widget can be dragged.
- [ ] Dragged positions persist after logout/login.
- [ ] Hide stops the selected widget immediately.
- [ ] Show restores it immediately.
- [ ] Repeated hide/show does not create duplicate redro-widget processes.
- [ ] Move each native widget and verify its saved position is restored after login.
- [ ] Check widget placement at different resolutions and scaling factors.

## Installer and installed system

- [ ] Install Redro OS shortcut is visible on the live desktop.
- [ ] Application-menu installer entry opens Archinstall in a terminal.
- [ ] Canceling the installer does not run Redro post-install actions.
- [ ] Complete installation only on a separate test drive with verified backups.
- [ ] Verify the target is mounted at `/mnt` when Archinstall returns.
- [ ] Redro package installs successfully into the target.
- [ ] NetworkManager and SDDM are enabled in the target.
- [ ] GRUB theme is applied when GRUB is selected.
- [ ] The user home receives Redro defaults without overwriting existing files.
- [ ] Remove the ISO and boot the installed system.
- [ ] Redro Welcome appears on the first installed login.
- [ ] Wallpaper, theme, panel, Dolphin, and widgets work in the installed session.
- [ ] Reboot once more and verify settings persist.

## Network, sound, storage, and power

- [ ] NetworkManager is active and Wi-Fi/Ethernet status is correct.
- [ ] Audio output and input devices are detected.
- [ ] Volume and mute tools open correctly.
- [ ] USB storage appears in Dolphin and can be safely ejected.
- [ ] Battery status appears when hardware exposes a battery.
- [ ] Display resolution and scaling are appropriate.
- [ ] Suspend/resume and reboot behave normally.

## Report results

For each issue, record exact steps, expected result, actual result, hardware model, ISO commit, and whether it is reproducible. Do not mark an item passed based only on a successful compile or ISO build.
