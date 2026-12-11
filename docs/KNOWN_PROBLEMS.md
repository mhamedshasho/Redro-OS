# Redro OS — Known Problems

Last reviewed: 2026-12-11

## First live ISO

- The image is experimental and intended for live-session evaluation.
- The graphical installer is not integrated. Do not treat this image as installable.
- Live-session persistence is not guaranteed; keep test notes outside the live session.
- The ISO workflow builds and uploads an artifact only. It does not publish a stable release.
- A successful build and boot-catalog check do not prove that the image boots on physical hardware.

## Desktop

- XFCE is the actual desktop environment; its behavior on the owner's hardware has not yet been recorded.
- The Redro panel profile includes an applications menu, launchers, task list, workspace switcher, system tray, audio indicator, clock, and session actions. Physical behavior remains to be verified.
- The native Qt 6 Control Center is compiled into the live image, but its launch and runtime behavior have not yet been verified in the live session.
- Arabic locale detection applies RTL direction, but a complete Arabic translation catalogue and per-screen RTL review are unfinished.
- Small-window sizing has been improved, but visual behavior at different resolutions and scaling factors is unverified.
- Conky clock, calendar, and system monitor startup need live-session verification.

## Hardware

- Only x86_64 is targeted.
- Intel and AMD graphics use the kernel/Mesa baseline; exact device support and acceleration are unverified.
- Proprietary NVIDIA drivers are not bundled. Nouveau compatibility and performance are unverified.
- Wi-Fi depends on the device's kernel driver and available linux-firmware; chipset-specific behavior is unverified.
- PipeWire/WirePlumber are included, but audio output and microphone input are unverified.
- Bluetooth and printing are outside the first live-image package scope.
- Battery information is available only when the kernel exposes a battery under /sys/class/power_supply.
- Secure Boot, suspend/resume, touchscreens, and unusual storage controllers are not verified.

## Control Center and backend

- Network status depends on NetworkManager and nmcli; in-app Wi-Fi selection and device management are not implemented.
- Audio status depends on wpctl or pactl; device switching and volume controls are not implemented inside Redro Control Center.
- Network and audio settings open external native tools when installed.
- Rust bridge-core validates protocol v1 requests but is still a library, not a running desktop service.
- The Qt frontend is not connected end-to-end to the Rust bridge.
- The updater, rollback, recovery flow, and graphical installer are not implemented.

## Test record

No physical-hardware test results have been recorded yet. Use:
- LIVE_TEST_GUIDE.md
- LIVE_TEST_REPORT.md
- HARDWARE_COMPATIBILITY.md

Do not mark a device supported until its exact model and observed test result are recorded.
