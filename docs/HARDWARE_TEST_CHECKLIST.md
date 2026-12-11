# Redro OS Hardware Validation Checklist

This checklist is for manual validation on a real PC or virtual machine. Automated tests are intentionally not part of this workflow.

## Before testing

- [ ] Record the ISO or package build commit.
- [ ] Confirm the machine boots to the XFCE desktop.
- [ ] Confirm the first-login setup completes without errors.
- [ ] Confirm the Redro Control Center opens.

## Desktop and appearance

- [ ] Confirm the Redro panel, application menu and clock appear.
- [ ] Confirm Nemo is the default file manager.
- [ ] Confirm Redro-Papirus-Dark icons load in dark mode.
- [ ] Switch to light mode and confirm Redro-Papirus icons load.
- [ ] Switch back to dark mode and confirm the preference persists after logout/login.
- [ ] Check GTK applications, Qt applications and window decorations for inconsistent colors.
- [ ] Check Arabic and English interface direction and text clipping.

## Display and responsive layout

- [ ] Open Control Center at the machine's native resolution.
- [ ] Check the compact navigation at a narrow window width.
- [ ] Check that every page remains reachable and scrollable.
- [ ] Check that long Arabic labels do not overlap buttons or cards.

## Bluetooth

- [ ] Confirm the Bluetooth service can be enabled from Redro Control Center.
- [ ] Confirm adapter power state is displayed and can be toggled.
- [ ] Start and stop device discovery.
- [ ] Enable the BlueZ pairing agent and verify it becomes the default agent.
- [ ] Pair and trust a test device; complete any system pairing confirmation prompt.
- [ ] Confirm each Bluetooth action reports success or failure in the page.
- [ ] Connect and disconnect a paired device.
- [ ] Confirm a missing adapter or inactive service is reported clearly.

## Network

- [ ] Scan for nearby Wi-Fi networks from the Redro page.
- [ ] Connect to a secured Wi-Fi network using the password dialog.
- [ ] Connect to an open Wi-Fi network without entering a password.
- [ ] Confirm an incorrect password reports a clear failure and the UI remains responsive.

- [ ] Confirm NetworkManager is active.
- [ ] Confirm Ethernet status is displayed correctly when connected.
- [ ] Turn Wi-Fi off and on from Redro Control Center.
- [ ] Confirm saved Wi-Fi profiles are listed.
- [ ] Connect to and disconnect from a saved profile.
- [ ] Confirm the page reports unavailable service clearly when NetworkManager is stopped.

## Audio

- [ ] Confirm PipeWire and WirePlumber are active.
- [ ] Confirm output devices are listed.
- [ ] Change the default output device.
- [ ] Raise and lower output volume.
- [ ] Mute and unmute output.
- [ ] Confirm input devices are listed without monitor sources.
- [ ] Change the default microphone and toggle microphone mute.
- [ ] Confirm unavailable audio services are reported clearly.

## Applications and file manager

- [ ] Search for an installed application.
- [ ] Filter applications by category.
- [ ] Add and remove a favorite, then restart Control Center and verify persistence.
- [ ] Launch an application from its details panel.
- [ ] Open Nemo and test common keyboard shortcuts.
- [ ] Test Redro context-menu actions in a folder.

## Hardware and session

- [ ] Check CPU, memory, storage and kernel information.
- [ ] Check battery reporting on a laptop.
- [ ] Test keyboard, mouse and touchpad settings shortcuts.
- [ ] Test USB storage mounting and safe removal.
- [ ] Test suspend and resume.
- [ ] Check logs for repeated Redro, NetworkManager, PipeWire or XFCE errors.

## Known scope limits to record

- Wi-Fi onboarding for a brand-new network (including password entry) is not yet implemented in the Redro network page.
- Bluetooth controls are available in a dedicated Redro page; pairing still depends on BlueZ/system confirmation prompts and must be validated on hardware.
- Per-application audio mixing is not yet implemented in the Redro sound page.
- Some device settings still open native XFCE settings tools.
- External application menus and dialogs depend on their upstream localization.
- Network and audio page commands run asynchronously; verify that slow or unavailable services do not freeze the Control Center UI and that navigating away during a pending operation causes no stale UI updates.

Record each issue with the hardware model, screen resolution, language, steps to reproduce and relevant logs.
