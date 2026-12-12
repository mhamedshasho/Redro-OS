# Redro OS — Runtime QA Checklist

Mark an item complete only after recording the environment and observed result.

## Automated and package checks

- [ ] KDE Plasma panel XML and plugin references validate.
- [ ] Required desktop packages exist in the Archiso package list.
- [ ] Native redro-widget executable and widget autostart entries exist and launch.
- [ ] KDE Plasma KDE configuration XML files parse.
- [ ] Rust bridge validator tests pass, including protocol boundaries.
- [ ] Qt 6 Control Center configures and compiles.
- [ ] Package contents include referenced launchers, scripts, themes, and defaults.
- [ ] ISO checksum matches the produced artifact.

## KDE Plasma session

Record distribution, kernel, KDE Plasma version, display server, resolution, scaling, and test date.

- [ ] Login starts KDE Plasma without manual commands.
- [ ] Panel, application menu, task list, tray, and clock respond.
- [ ] Dolphin launches from menu, folder associations, and Control Center.
- [ ] Terminal and application launchers work.
- [ ] Workspace switching and window management work.
- [ ] Session logout and shutdown behave normally.
- [ ] Clock, calendar, and system monitor widgets start independently.
- [ ] Widgets can be moved, hidden, and restored.
- [ ] Widget settings persist after logout/login where intended.

## Control Center and Welcome

- [ ] Control Center opens from the application menu.
- [ ] Overview shows valid values or a clear unavailable state.
- [ ] Application search and launch handle errors without crashing the Control Center.
- [ ] Widget controls do not create duplicate processes.
- [ ] Appearance changes persist and update GTK applications.
- [ ] Network/audio shortcuts open installed native tools.
- [ ] Long pages remain accessible through scrolling.
- [ ] Welcome appears at the intended first-login point and can be reopened.
- [ ] Keyboard focus, accessible labels, and contrast are reviewed.

## Localization and display

- [ ] English LTR layout is correct.
- [ ] Arabic RTL layout is correct.
- [ ] Mixed Arabic/English text and Arabic filenames remain readable.
- [ ] No clipped controls at 1024×768 and 1366×768.
- [ ] Scaling at 125% and 150% remains usable.
- [ ] Keyboard-only navigation is possible.

## Hardware matrix

- [ ] UEFI boot.
- [ ] Legacy BIOS boot, if retained in the release target.
- [ ] Intel graphics.
- [ ] AMD graphics.
- [ ] NVIDIA graphics, where the driver path is supported.
- [ ] Ethernet and Wi-Fi.
- [ ] PipeWire audio input/output.
- [ ] USB and internal storage.
- [ ] Battery reporting on a laptop.
- [ ] Suspend/resume and shutdown.
- [ ] Idle memory and CPU usage measured.

## Critical recovery

- [ ] Control Center can be reopened after its process exits.
- [ ] Desktop recovery helper is available and does not intentionally log out.
- [ ] Panel/window-manager/desktop recovery is verified in a live session.
- [ ] Failed update behavior is tested only in a disposable VM snapshot.
- [ ] Boot repair is tested only against a disposable VM disk.
- [ ] User files remain intact after recovery tests.

## Release gate

- [ ] Automated checks pass.
- [ ] VM boot results are recorded separately from hardware results.
- [ ] Owner hardware results and known limitations are recorded.
- [ ] Installer and recovery status are accurately described.
- [ ] Update and rollback design has been reviewed.
- [ ] All Critical items in the Release Acceptance Matrix pass before stable release.

A successful compile is not a boot test. A headless session is not physical-hardware validation.
