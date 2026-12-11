# Redro OS — Live Hardware Validation Checklist

This checklist is for the project owner's real-device session. CI compilation is not a substitute for testing the desktop on hardware.

## Before the session

- [ ] Use a development package built from the intended branch commit.
- [ ] Keep a recovery USB or known-good OS available.
- [ ] Record the machine model, CPU, RAM, graphics adapter, Wi-Fi adapter, audio chipset and display resolution.
- [ ] Do not overwrite an existing operating system during this validation pass.
- [ ] ISO generation remains paused until the project owner explicitly approves it.

## Desktop and first login

- [ ] SDDM opens and the XFCE session starts.
- [ ] Redro Welcome opens only on first login and saves region, language and appearance.
- [ ] Whisker menu shows the Redro start artwork.
- [ ] Nemo opens as the default file manager.
- [ ] Papirus application, MIME, device and status icons render correctly.
- [ ] Redro-Papirus-Dark and Redro-Papirus switch with Dark/Light appearance.
- [ ] Check GTK applications, panel, window decorations, tooltip and dialogs.
- [ ] Check Arabic RTL and English LTR.
- [ ] Check Control Center at 360 px, 480 px, 760 px and desktop widths.
- [ ] Check desktop widgets start, can be moved and can be disabled.

## Network page

- [ ] NetworkManager is active and the status appears in Redro.
- [ ] Wi-Fi radio can be enabled and disabled.
- [ ] Existing saved Wi-Fi profile can connect and disconnect.
- [ ] Ethernet status is reflected after cable insertion/removal.
- [ ] VPN or other saved profile is listed if configured.
- [ ] Refresh updates status and saved profiles.
- [ ] Confirm failures are understandable when NetworkManager is stopped or unavailable.

Current scope: the Redro UI manages saved NetworkManager profiles. First-time Wi-Fi password onboarding and Bluetooth pairing are not implemented yet.

## Sound page

- [ ] PipeWire and WirePlumber are active.
- [ ] Output devices are listed and default output selection works.
- [ ] Input devices are listed and default microphone selection works.
- [ ] Output volume changes in 5% steps.
- [ ] Output mute toggles correctly.
- [ ] Microphone mute toggles correctly.
- [ ] Test analog, HDMI, USB and Bluetooth audio devices when available.
- [ ] Confirm unavailable audio services produce a clear status rather than a crash.

Current scope: output volume and mute plus input mute are provided. Per-application volume mixing is not implemented yet.

## Applications, storage and devices

- [ ] Application discovery, categories, search, favorites and launch.
- [ ] External USB storage appears in Nemo and can be safely ejected.
- [ ] Keyboard, mouse, touchpad and display settings launch correctly.
- [ ] Battery and storage status match system tools where applicable.
- [ ] Suspend/resume and reboot behave normally.

## Report results

For each issue, record: page, exact steps, expected result, actual result, hardware model, screenshot if useful, and whether it is reproducible. Do not mark an item passed based only on a successful compile.
