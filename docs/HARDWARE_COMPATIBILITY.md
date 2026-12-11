# Redro OS hardware compatibility

**Status: experimental; no hardware is certified yet.**

This document records what is included in the first live image and what remains unknown. A package being present does not prove that a particular device works.

## Supported image architecture

| Area | Current scope | Verification |
|---|---|---|
| CPU architecture | x86_64 only | Profile target |
| Legacy BIOS | Syslinux boot files included | Not yet tested on physical hardware |
| UEFI | systemd-boot files included | Not yet tested on physical hardware |
| Secure Boot | No Redro signing/enrollment flow configured | Not verified; assume unsupported for this test image |
| Desktop | XFCE on X11 | Awaiting owner live test |
| Native Control Center | Qt 6 application included in the image build | Build is checked; live launch awaits owner test |

## Hardware notes and limitations

| Component | Included foundation | Current limitation |
|---|---|---|
| Intel graphics | Linux kernel, Mesa, linux-firmware | Specific generations and acceleration are unverified |
| AMD graphics | Linux kernel, Mesa, linux-firmware | Older GPUs may have limited or unavailable acceleration; exact models are unverified |
| NVIDIA graphics | Kernel and Mesa baseline only | Proprietary NVIDIA driver is not bundled; nouveau behavior and performance are unverified |
| Wi-Fi | NetworkManager, wpa_supplicant, linux-firmware | Chipset-specific firmware and connection behavior are unverified |
| Ethernet | Kernel networking and NetworkManager | Device-specific behavior is unverified |
| Audio | PipeWire, pipewire-pulse, WirePlumber, XFCE audio plugin | Device detection, microphone input, output switching, and volume keys are unverified |
| Bluetooth | No dedicated Bluetooth stack is included in the current package list | Not part of the first live-image target |
| Battery | Control Center reads kernel power-supply data when available | Desktop PCs show unavailable; laptop reporting is unverified |
| Suspend/resume | No hardware-specific validation | Not verified |
| Printers/scanners | No dedicated printing stack in the current package list | Not part of the first live-image target |
| Touchscreens | No device-specific configuration or validation | Not verified |
| Storage | Linux kernel and read-only inventory utilities | NVMe/SATA/USB detection must be checked on the target machine |

## Resource expectations

No minimum RAM, CPU, or graphics requirement is being published yet. Measure idle and working memory use during the first live session before setting minimum requirements.

## First hardware report

Record the exact CPU model and installed RAM, graphics adapter and kernel driver, motherboard or laptop model, firmware mode, Secure Boot state, Ethernet/Wi-Fi chipset, audio devices, display resolution, suspend/resume and shutdown observations, ISO filename, commit, and SHA-256.

Do not mark a component supported based only on package presence. Record the observed result, device model, and any relevant logs.
