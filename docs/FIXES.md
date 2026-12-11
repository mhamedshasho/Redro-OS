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

- Added a default XFCE panel profile with application menu, Redro/file-manager/terminal launchers, task list, workspace switcher, system tray, audio indicator, clock, and session actions.
- Added structural validation for XFCE panel plugin references and launchers, plus a headless XFCE session smoke-test job. The smoke-test result is pending and no physical-hardware runtime claim is made.
- Made Control Center page content vertically scrollable to improve access to long pages on smaller displays.

- Added native CTest coverage for desktop-entry identifier validation, including malformed IDs, non-ASCII input, and the 255-byte boundary.
- Improved the Qt application catalog with theme icons, desktop-ID search, keyboard activation, explicit empty-catalog messaging, and refresh accessibility labels.
- Improved Arabic locale detection using Qt's system locale and LC_ALL/LC_MESSAGES/LANG environment precedence.
- Restricted widget startup toggles to the three known Redro widgets and made appearance preference write failures visible.
- Added CPU model fallback through device-tree metadata and displayed root filesystem free space in GiB.
