# Redro OS — Hardware Compatibility

**Status: experimental. No physical hardware is certified yet.**

A driver or package being present does not prove that a particular device works.

## Current target

- Architecture: x86_64.
- Desktop: KDE Plasma on X11.
- Graphics: Linux kernel and Mesa baseline, with configured firmware and microcode.
- Network: NetworkManager and wpa_supplicant.
- Audio: PipeWire, pipewire-pulse, and WirePlumber.
- Display: Xorg/XRandR.
- File manager: Dolphin.

## Compatibility matrix

| Component | Current foundation | Unverified behavior |
|---|---|---|
| Intel graphics | Kernel, Mesa, firmware | Model-specific acceleration, suspend/resume, hot-plug |
| AMD graphics | Kernel, Mesa, firmware | Older GPU support, acceleration, multi-monitor behavior |
| NVIDIA graphics | Kernel/Mesa baseline | nouveau behavior and proprietary-driver path |
| Wi-Fi | NetworkManager, wpa_supplicant, firmware packages | Chipset firmware and reconnect behavior |
| Ethernet | Kernel networking and NetworkManager | Device-specific behavior and link recovery |
| Audio | PipeWire/WirePlumber and KDE Plasma tools | Input/output detection, HDMI/USB routing, volume keys |
| Bluetooth | Not a validated first-image capability | Stack, firmware, pairing, reconnect |
| Battery | Control Center reads kernel power-supply interfaces | Laptop-specific reporting and power events |
| Storage | Kernel storage support and inventory tools | NVMe/SATA/USB detection and safe removable-media workflows |
| Suspend/resume | No hardware certification | Device-specific sleep and wake behavior |
| Touchscreens | No device-specific certification | Touch input, calibration, rotation |

## Resource expectations

No minimum RAM, CPU, or GPU requirement is certified. Measure idle and working resource use on documented hardware before publishing requirements.

## Required hardware report

Record exact computer/motherboard model, CPU, RAM, GPU and kernel driver, firmware mode, Secure Boot state, display resolution/scaling, Wi-Fi/Ethernet chipset, audio devices, storage controllers, suspend/resume, shutdown, ISO filename, commit, and SHA-256.

Remove serial numbers, MAC addresses, and personal identifiers before sharing logs.

## Acceptance rule

Mark hardware as supported only after the actual device model has been tested and the observed result, driver, environment, and relevant logs are recorded.
