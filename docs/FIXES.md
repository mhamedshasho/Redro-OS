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
