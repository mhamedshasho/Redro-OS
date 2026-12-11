# Redro OS — Runtime QA Checklist

This checklist separates source-level checks from actual desktop and hardware validation. Mark an item complete only after recording the environment and observed result.

## Automated checks

- [ ] XFCE panel XML and plugin references validate.
- [ ] Required XFCE packages are present in the Archiso package list.
- [ ] Conky autostart entries and configuration files exist.
- [ ] Every XFCE xfconf XML file parses successfully.
- [ ] Rust bridge validator tests pass, including protocol size and identifier boundaries.
- [ ] C ABI error-code tests match the bridge API documentation.
- [ ] JavaScript prototype tests pass.
- [ ] Qt 6 native host configures and compiles with warnings treated as errors.

## XFCE desktop session

Record: distribution, kernel, XFCE version, display server, resolution, scaling, and test date.

- [ ] Login starts XFCE without a manual command.
- [ ] Redro panel appears and remains responsive.
- [ ] Applications menu opens.
- [ ] Redro, file manager, and terminal launchers work.
- [ ] Task list tracks opened windows.
- [ ] Workspace switcher changes workspaces.
- [ ] System tray and audio indicator load.
- [ ] Clock displays the correct local time.
- [ ] Session actions log out and shut down through XFCE.
- [ ] Conky clock, calendar, and system monitor start independently.
- [ ] Each Conky widget can be moved, minimized, and closed.
- [ ] Widget startup toggles persist after logout and login.

## Redro Control Center

- [ ] Control Center opens from the desktop application menu.
- [ ] Overview values are read-only and show an unavailable state when a source is missing.
- [ ] Application search filters installed desktop entries.
- [ ] Refresh reloads the application catalog.
- [ ] Launching an application reports failures without crashing the Control Center.
- [ ] Widget startup settings update safely and survive interrupted writes.
- [ ] Dark and Light appearance preferences persist after restart.
- [ ] XFCE theme changes are reflected by native GTK applications.
- [ ] Network and audio shortcuts open only installed native tools.
- [ ] Long pages remain accessible through scrolling.
- [ ] Keyboard focus, accessible names, and readable contrast are verified.

## Localization and display

- [ ] English layout is correct in LTR mode.
- [ ] Arabic layout is correct in RTL mode.
- [ ] All visible strings have reviewed Arabic translations.
- [ ] No clipped controls at 1024×768.
- [ ] No clipped controls at 1366×768.
- [ ] Scaling at 125% and 150% remains usable.
- [ ] Keyboard-only navigation is possible.

## Hardware matrix

For the first live-image milestone, the project owner will test the ISO directly on real hardware. VM testing remains useful for later installer work.

- [ ] UEFI boot.
- [ ] Legacy BIOS boot, if retained in the release target.
- [ ] Intel graphics.
- [ ] AMD graphics.
- [ ] NVIDIA graphics, where supported drivers are available.
- [ ] Ethernet and Wi-Fi.
- [ ] PipeWire audio input and output.
- [ ] USB storage and internal storage.
- [ ] Battery and power reporting on a laptop.
- [ ] Suspend/resume and shutdown.
- [ ] Idle memory and CPU usage measured after login.

## Backend integration gate

- [ ] Success and error response schemas are frozen.
- [ ] A local IPC transport is selected and documented.
- [ ] Service lifecycle, timeouts, cancellation, and reconnect behavior are tested.
- [ ] The service accepts only bounded local requests from the current user session.
- [ ] No shell execution, arbitrary paths, or privileged actions are exposed.
- [ ] Qt-to-Rust request/response integration passes end-to-end tests.

## Release gate

- [ ] All blocking automated checks pass.
- [ ] Owner's live-hardware test results and known limitations are recorded.
- [ ] Physical-hardware results and known limitations are documented.
- [ ] Installer and recovery status are accurately described.
- [ ] Update and rollback design has been reviewed.
- [ ] Project owner reviews the live-test report before any public stable release.

A CI compile is not a boot test. A headless session is not physical-hardware validation. Do not mark the project stable while release-gate items remain open.
