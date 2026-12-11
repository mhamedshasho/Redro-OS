# Redro OS — Fixes

This file records verified repository changes. A successful CI build is not proof of runtime behavior on physical hardware.

## 2026-12-11

- Added battery detection from `/sys/class/power_supply`; systems without a battery report that it is unavailable.
- Added read-only NetworkManager connectivity status through `nmcli`, with a clear unavailable state if the utility or service cannot provide status.
- Added read-only audio output status using PipeWire's `wpctl`, with PulseAudio-compatible `pactl` fallback.
- Added direct launchers for native network connection and audio mixer settings when those utilities are installed.
- Added Arabic locale detection to apply right-to-left layout direction in the native control center.
- Reduced the control-center default window size and minimum dimensions to improve behavior on smaller displays.
- Expanded Rust bridge validator tests for malformed JSON, invalid request IDs, unknown methods, parameter shape, extra launch parameters, and invalid desktop-entry identifiers.
- Added a versioned protocol contract document and explicit known-problems tracking.

## 2026-12-11 — ISO testing preparation

- Added Nemo and Papirus icon theme packages to the live profile and set Nemo as the default directory handler for the live user.
- Added the native Qt 6 Redro desktop package to the testing image through a temporary CI-only local package repository.
- Added an opt-in, manually confirmed ISO build workflow that uploads an Actions artifact only and does not publish GitHub Releases.
- Corrected workflow validation to match the actual tty1 autologin and `startx` XFCE startup scripts.
- Added a testing guide and expanded VM and hardware checklists. No new ISO artifact has been built or boot-tested by these documentation and configuration changes alone.

## 2026-12-11 — Desktop shell and first-run work (runtime validation pending)

- Added a native Qt 6 first-run Welcome application with shortcuts to the Control Center, Nemo, display settings, and network settings. It is installed through the Redro package and uses a per-user completion marker; the welcome screen can be reopened with `redro-welcome --show`.
- Added a system-wide XFCE autostart entry so the welcome application is available in live sessions and package-based installed systems.
- Added a dedicated XFCE bottom-panel profile with an application menu, task list, system tray, clock, and session actions.
- Reinforced Nemo as the default directory handler at system and new-user levels, and corrected the Control Center File Manager shortcut to launch Nemo rather than Thunar.
- Added an immediate Show now action to restore a closed Conky widget from the widget manager.
- Refined clock, calendar, and system-monitor widget presentation.
- Added preferred-mode display initialization through XRandR without hard-coding one resolution for all hardware.
- Added a local Archiso rebuild script. The build remains experimental; CI compilation and ISO assembly must complete before runtime validation.
