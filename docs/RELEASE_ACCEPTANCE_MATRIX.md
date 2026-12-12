# REDRO OS — Release Acceptance Matrix

**Priority:** Critical → High → Medium. A stable release is blocked until every Critical gate passes with recorded runtime evidence.

## Result vocabulary

- PASS: reproduced on the recorded ISO/commit with evidence.
- FAIL: expected behavior was not met.
- BLOCKED: implementation or safe test environment is unavailable.
- NOT RUN: no valid test evidence exists.

A compile, static check, package build, or boot splash is not a runtime pass.

## Critical gates

| ID | Area | Acceptance criteria | Verification | Initial status |
|---|---|---|---|---|
| C-01 | Desktop crash / session preservation | Restarting a failed desktop component does not force logout; session and saved data remain intact; components can be reopened. | Disposable VM; save test files, open multiple apps, recover panel/window manager/desktop, verify session and files. | NOT RUN |
| C-02 | Update failure / recovery | Failed or interrupted package transactions leave the system bootable, report the failure, and have a documented, tested recovery path. | Disposable VM snapshot only; simulate controlled transaction failure and verify package consistency and recovery. | BLOCKED |
| C-03 | Boot failure / repair | A documented repair path is available from live/recovery media and does not overwrite user data. | Disposable VM snapshot; test a recoverable boot configuration failure and restore bootability. | BLOCKED |

## High-priority gates

| ID | Area | Acceptance criteria | Verification | Initial status |
|---|---|---|---|---|
| H-01 | GPU compatibility | A usable graphical session starts on supported adapters; accelerated rendering works when available; fallback remains usable. | QEMU standard VGA/virtio-vga, then representative physical GPUs; record driver and renderer. | NOT RUN |
| H-02 | Display switching | Resolution, scaling, monitor hot-plug, and primary-display changes do not leave the interface blank or inaccessible. | VM resize and physical single/multi-monitor tests. | NOT RUN |
| H-03 | File manager | Dolphin is the actual default; folders and supported files open; copy/move/rename/delete and removable-media workflows work. | Disposable test files and USB media; verify launcher and MIME associations. | NOT RUN |
| H-04 | Network | NetworkManager reports accurate state; Wi-Fi/Ethernet connect and recover after disconnect/reconnect. | VM NAT baseline plus physical adapters; record driver and recovery behavior. | NOT RUN |
| H-05 | Audio | PipeWire/WirePlumber start where supported; output, mute, volume, and device changes work; missing devices do not crash UI. | VM audio plus physical analog/HDMI/USB tests. | NOT RUN |

## Medium-priority gates

| ID | Area | Acceptance criteria | Verification | Initial status |
|---|---|---|---|---|
| M-01 | Widgets | Widgets show/hide and reposition without duplicate processes or KDE Plasma instability; positions persist where intended. | Repeated toggle, drag, logout/login, and display-change tests. | NOT RUN |
| M-02 | RTL / Arabic | Arabic layout, navigation, labels, menus, filenames, and mixed-direction text remain usable; English LTR remains correct. | Review Control Center, Welcome, menus, dialogs, Dolphin, and narrow widths in both locales. | NOT RUN |
| M-03 | Performance | Idle and representative workload resource use is measured at 2/4/8 GB; no unsupported minimum-hardware claim is made. | Same VM workload at each memory tier; record RAM, zram, CPU, stalls, and failures. | NOT RUN |

## Evidence required

Record ISO filename, commit SHA, SHA-256, date, tester, VM/hardware model, firmware mode, CPU, RAM, GPU, display, network adapter, audio device, exact steps, expected/actual result, logs, and screenshot/video where useful.

## Release decision

- Any Critical FAIL blocks release.
- Any Critical BLOCKED status blocks a stable-release claim.
- High-priority failures require a fix or an explicit, owner-approved compatibility limitation.
- Medium-priority failures remain documented with a follow-up owner.
- VM, CI, and physical-hardware evidence must be labeled separately.

## Current known blockers

The current project TODO still lists live-session recovery verification, update-failure recovery, boot repair, and end-to-end installation as open. The updater invokes pacman through a terminal; do not claim automatic rollback or recovery until implemented and tested.
