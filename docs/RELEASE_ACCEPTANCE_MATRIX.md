# REDRO OS — Release Acceptance Matrix

**Owner:** Redro OS project  
**Priority order:** Critical → High → Medium  
**Rule:** No Critical gate may be waived for a release. A build, static check, or successful boot attempt is not a pass unless the observable behavior below is recorded.

## Result vocabulary

- **PASS:** Reproduced on the stated ISO/commit and evidence is attached.
- **FAIL:** The expected behavior was not met.
- **BLOCKED:** The required implementation, test environment, or safe test procedure is unavailable.
- **NOT RUN:** No valid test evidence exists yet.

Never convert an untested item into PASS based on source inspection or CI compilation.

## Critical gates

| ID | Area | Acceptance criteria | Safe verification | Initial status |
|---|---|---|---|---|
| C-01 | Desktop crash / session preservation | After restarting the desktop shell/window manager, the user can return to the same login session; open documents and user data remain intact; no forced logout or data loss occurs. | Disposable VM; create and save test files, open multiple applications, restart only the desktop session component, verify session and files. Record whether applications survive or recover. | NOT RUN |
| C-02 | Update failure / recovery | An interrupted or failed package transaction leaves the system bootable, reports the failure clearly, and provides a documented rollback/recovery path. Package database and installed package state remain consistent. | Disposable VM snapshot only; simulate interruption in a controlled test image, never on a user's primary OS. Verify recovery and package consistency. | BLOCKED |
| C-03 | Boot failure / repair | A failed normal boot has a documented, accessible recovery path from installation media or a recovery entry; user data is not overwritten by repair. | Disposable VM with snapshot; test recovery instructions and confirm the installed virtual disk remains intact. | BLOCKED |

## High-priority gates

| ID | Area | Acceptance criteria | Safe verification | Initial status |
|---|---|---|---|---|
| H-01 | GPU compatibility | Desktop reaches a usable graphical session on supported adapters; accelerated rendering is used when available; unsupported acceleration falls back without a blank screen or crash. | VM standard VGA and virtio-vga, then representative physical GPUs; record renderer, driver, logs, and artifacts. | NOT RUN |
| H-02 | Display switching | Resolution, scaling, monitor connection/disconnection, and primary-display changes do not leave the desktop blank, off-screen, or inaccessible. | VM display resize plus physical single/multi-monitor checks; verify panel, dialogs, and Control Center remain reachable. | NOT RUN |
| H-03 | File manager | Nemo launches as the configured directory handler; browse directories, open supported files, copy/move/rename/delete test data, handle removable media, and recover cleanly from inaccessible locations. | Use disposable files and USB test media; never use irreplaceable data. | NOT RUN |
| H-04 | Network | NetworkManager reports correct state; Wi-Fi/Ethernet can connect; disconnect/reconnect and DHCP renewal recover without desktop failure. | VM NAT for baseline and physical Wi-Fi/Ethernet hardware; record adapter, driver, and reconnect time. | NOT RUN |
| H-05 | Audio | PipeWire/WirePlumber start where supported; selected output produces audible test sound; mute/volume and device changes work; missing devices/services do not crash the UI. | VM audio device and physical analog/HDMI/USB outputs; record sink/source and service status. | NOT RUN |

## Medium-priority gates

| ID | Area | Acceptance criteria | Safe verification | Initial status |
|---|---|---|---|---|
| M-01 | Widgets | Clock, calendar, and monitor widgets can be shown/hidden and repositioned; repeated actions do not create duplicate processes or destabilize XFCE. | Repeated hide/show, drag, logout/login, and resolution-change tests; inspect process count. | NOT RUN |
| M-02 | RTL / Arabic | Arabic direction, alignment, navigation, labels, menus, and mixed Arabic/English text remain readable and usable; English LTR remains correct. | Review Control Center, menus, dialogs, file manager, and narrow widths in both locales. | NOT RUN |
| M-03 | Performance | Idle and representative workload resource use is measured at 2 GB, 4 GB, and 8 GB RAM; no unsupported minimum-RAM claim is made; UI remains responsive and memory is reclaimed after apps close. | Same VM configuration and workload for each memory tier; record idle/peak RAM, zram, CPU, stalls, and failures. | NOT RUN |

## Evidence required for every result

Record the ISO filename, Git commit SHA, SHA-256, date, tester, VM or hardware model, firmware mode, CPU, RAM, GPU, display, network adapter, audio device, exact steps, expected result, actual result, logs, and screenshot/video where useful.

## Release decision

- Any **FAIL** in C-01, C-02, or C-03 blocks release.
- Any **BLOCKED** Critical gate blocks a stable-release claim.
- High-priority failures block release until fixed or explicitly scoped out with a documented compatibility limitation approved by the project owner.
- Medium-priority failures remain visible in release notes and must have an owner and follow-up issue.
- VM/CI evidence and physical-hardware evidence must be labeled separately.
- A successful ISO build or boot splash detection is not proof that the desktop, installer, updates, or recovery work.

## Current known implementation gaps

The repository's current status documentation says the graphical installer, signed Redro update repository, graphical update transaction service, and recovery workflow are not implemented. The current update action invokes the system package manager directly. Therefore update-failure recovery and boot repair must remain **BLOCKED** until an actual recovery design and safe tests exist. Do not claim rollback or session restoration without implementing and verifying them.
