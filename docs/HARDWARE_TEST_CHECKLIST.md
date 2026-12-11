# Redro OS — Live Hardware Validation Checklist

This checklist is for the project owner's real-device session after the testing ISO passes the VM boot gates. CI compilation is not a substitute for testing the desktop on hardware.

## Before the session

- [ ] Use the testing ISO artifact from the intended branch and record its SHA-256.
- [ ] Keep a recovery USB or known-good OS available.
- [ ] Record machine model, CPU, RAM, graphics adapter, Wi-Fi adapter, audio chipset, and display resolution.
- [ ] Boot in live mode only. Do not start installation or modify existing disks.
- [ ] Keep the machine connected to power during testing.

## First boot and desktop

- [ ] Legacy BIOS boot reaches the live desktop.
- [ ] UEFI boot reaches the live desktop.
- [ ] tty1 autologin starts Xorg and the XFCE session.
- [ ] The live account is the unprivileged `redro` user.
- [ ] Whisker menu and XFCE panel respond.
- [ ] Nemo opens and is the default handler for directories.
- [ ] Papirus-Dark icons render in Nemo, the panel, and the application menu.
- [ ] Redro wallpaper and branding assets are present.
- [ ] Redro Control Center opens from the application menu.
- [ ] Redro Overview displays valid system data or a clear unavailable state.
- [ ] Redro Applications search and launch work.
- [ ] Conky clock, calendar, and system monitor start and remain movable.
- [ ] Arabic RTL and English LTR are checked where translations exist.
- [ ] Keyboard navigation, display scaling, and small-window behavior are checked.

## Network

- [ ] NetworkManager is active and status is reflected in the desktop.
- [ ] Wi-Fi adapter is detected.
- [ ] Ethernet status changes after cable insertion/removal.
- [ ] Saved connection profiles are visible where present.
- [ ] Failure states are understandable if NetworkManager is unavailable.

Current scope: Redro UI can inspect saved NetworkManager profiles. First-time Wi-Fi onboarding and Bluetooth pairing are not complete.

## Audio

- [ ] PipeWire and WirePlumber start.
- [ ] Output and input devices are detected where supported.
- [ ] Test analog, HDMI, and USB audio where available.
- [ ] Missing audio services produce a clear status rather than a crash.

Current scope: the live profile includes PipeWire. Full device routing and per-application mixing in Redro Control Center are not complete.

## Storage, devices, and power

- [ ] USB devices appear in the read-only hardware report.
- [ ] Block storage is listed without mounting or modifying disks.
- [ ] Keyboard, pointer, touchpad, and display work.
- [ ] Battery status matches system interfaces where applicable.
- [ ] Suspend/resume, reboot, and shutdown are checked without touching installed disks.

## Report results

For each issue, record: page or component, exact steps, expected result, actual result, machine model, relevant logs, screenshot if useful, and reproducibility. Do not mark an item passed based only on a successful compile.
