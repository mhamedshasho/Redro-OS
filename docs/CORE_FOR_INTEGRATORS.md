# Redro OS Core — Integration Guide

## Purpose

Redro OS is intended to be a reusable Linux platform, not only a desktop distribution. Developers may evaluate its base system, native services, packaging approach, and Redro components for workstations, kiosks, laboratory systems, industrial computers, control-room terminals, and other dedicated devices.

This document describes an integration direction. It does **not** claim that Redro OS is already certified, hardened, or validated for industrial deployment.

## Understand the core

Redro is built on Arch Linux. Linux remains responsible for the kernel, device drivers, processes, memory, filesystems, networking, permissions, and package management.

| Layer | Responsibility | Current state |
|---|---|---|
| Linux platform | Kernel, drivers, systemd, storage, network and device access | Arch Linux base is configured; hardware validation is ongoing |
| Desktop session | KDE Plasma session, window manager, panel and desktop services | Current desktop foundation |
| Redro Control Center | Native Qt 6 interface for Redro settings and system overview | Early implementation; runtime validation remains |
| bridge-core | Rust library for validating bounded, versioned JSON requests | Validator exists; it is not a running daemon |
| Privileged service boundary | Narrow, authorized operations requiring elevated permissions | Design work required; not implemented |
| Web documentation | Guides, project status, releases and contribution paths | GitHub Pages |

The HTML/CSS/JavaScript website is documentation and a browser preview only. It is not the operating-system shell.

## Reusing Redro on another device

Before adapting the system, identify the device's CPU architecture, boot firmware, RAM, storage, graphics, network interfaces, peripherals, kernel-driver requirements, and recovery method.

Potential evaluation targets:

- **Industrial PCs and operator terminals:** HMI frontends, dashboards, maintenance terminals, and local monitoring interfaces.
- **Kiosks and information displays:** locked-down single-purpose sessions with a controlled application set.
- **Laboratory and measurement computers:** local data acquisition interfaces when the required vendor drivers and device APIs are available.
- **Small office or education devices:** managed workstations and shared terminals.
- **Dedicated appliances:** devices with a known hardware bill of materials and a controlled update/recovery process.

These are possible adaptation scenarios, not currently certified Redro product profiles.

## Industrial and embedded deployment checklist

1. **Hardware qualification:** test the exact CPU, board revision, BIOS/UEFI, storage controller, GPU, NIC, serial ports, USB devices, touchscreens, and fieldbus adapters.
2. **Architecture:** confirm x86_64 support. ARM or other architectures require a separate port, kernel configuration, bootloader work, and package/build validation.
3. **Kernel and timing:** determine whether standard Linux scheduling is sufficient. Hard real-time requirements may require a separately evaluated PREEMPT_RT kernel and measured worst-case latency.
4. **I/O and protocols:** integrate vendor-supported Linux drivers and documented interfaces for serial, Modbus, CAN, OPC UA, GPIO, or other required equipment. No protocol or hardware support should be assumed without testing.
5. **Reliability:** define watchdog behavior, power-loss handling, filesystem strategy, health monitoring, backups, rollback, and a tested recovery image.
6. **Security:** use least-privilege accounts, signed packages, controlled update sources, restricted network exposure, audit logs, and a documented vulnerability-response process.
7. **Operations:** define remote maintenance, physical access policy, service windows, offline update procedures, and long-term ownership of the device image.
8. **Acceptance testing:** run soak tests and hardware-in-the-loop tests on the actual equipment. Record results for every supported hardware revision.

Do not deploy an experimental build directly on a production machine controlling hazardous equipment. Keep safety interlocks and certified safety controllers independent of the desktop OS. Redro is not a safety PLC, functional-safety controller, or substitute for a certified industrial control system.

## Extending the Rust bridge core

The current bridge-core is a request validator, not an operating service. Its job is to reject malformed or unexpected requests before a future host component handles an explicitly supported operation.

Current protocol v1 characteristics:

- UTF-8 JSON request envelope.
- Maximum message size: 16 KiB.
- Protocol version: 1.
- Required fields: version, requestId, method, and params.
- Unknown envelope fields, methods, and unexpected parameters are rejected.
- Current methods: system.getStatus, apps.list, and apps.launch.
- Application launch uses a validated desktop-entry identifier, not an arbitrary executable path.

### Rules for adding a method

1. Describe one narrow capability and its exact parameter schema.
2. Define success, failure, timeout, cancellation, and unavailable-device behavior.
3. Validate all input in Rust; treat UI, network, and peripheral data as untrusted.
4. Return structured data; do not expose a general-purpose shell or unrestricted filesystem API.
5. Keep privileged operations in a separate service with a minimal interface and explicit authorization.
6. Add unit tests for valid input, malformed input, boundary values, unknown fields, and permission failures.
7. Add integration tests on the target hardware before marking the method supported.
8. Document protocol compatibility and migration behavior before changing a released contract.

### Example request

```json
{
  "version": 1,
  "requestId": "device-status-001",
  "method": "system.getStatus",
  "params": {}
}
```

This example requests a read-only status snapshot. It does not imply that a device-control API exists.

## Contribution workflow

1. Read ARCHITECTURE.md, BRIDGE_API.md, and PROJECT_STATUS.md.
2. Open a GitHub Issue before large changes. Include the use case, target hardware, expected behavior, and test evidence.
3. Keep changes focused and avoid mixing unrelated refactors.
4. Add tests and update documentation with every behavior or API change.
5. Submit a pull request with build output, test results, hardware details, known limitations, and screenshots/logs where useful.
6. Never label a feature hardware-supported based only on a successful compile.

Useful contribution channels:

- [Report a bug or propose a feature](https://github.com/mhamedshasho/Redro-OS/issues)
- [Review source code](https://github.com/mhamedshasho/Redro-OS)
- [Check automated builds](https://github.com/mhamedshasho/Redro-OS/actions)
- [Browse releases](https://github.com/mhamedshasho/Redro-OS/releases)

## What evidence to include in a hardware report

- Device manufacturer and exact model / board revision.
- CPU architecture and model, RAM, storage, GPU, BIOS/UEFI version.
- Linux kernel and Redro package versions.
- Peripheral model and connection type.
- Reproduction steps and expected versus actual result.
- Relevant logs with secrets, serial numbers, personal data, and network credentials removed.
- Whether the result is repeatable and whether a recovery path was tested.

## Current limitations

Redro is under active development and is not a stable industrial distribution. The native control center is early-stage, bridge-core is not a daemon, Qt-to-Rust end-to-end integration is incomplete, and privileged service design, installer, graphical updater, and production ISO are not complete. Hardware compatibility, real-time performance, security certification, and long-term support have not been established.

Contributors are welcome to help define and test these capabilities. Please report measured results honestly, including failures and unsupported hardware.
