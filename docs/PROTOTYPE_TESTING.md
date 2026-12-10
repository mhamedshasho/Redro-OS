# Desktop Prototype Test Plan

## Purpose

Validate the browser-based desktop interaction model before connecting it to Linux. This is a UI prototype only; it does not manage host files, launch native programs, or change operating-system settings.

## Run locally

Open `desktop/prototype/index.html` in a modern browser. No package installation, network service, or build step is required for this prototype.

## Manual checks

- [ ] Desktop renders at 320 px, 768 px, and desktop widths.
- [ ] Launcher opens from the welcome action, Redro button, and dock.
- [ ] Launcher search filters the application tiles.
- [ ] Escape closes the launcher and application window.
- [ ] Ctrl+K opens the launcher.
- [ ] Files, Store, and Terminal show honest preview-only states.
- [ ] Settings opens and switches between English and Arabic.
- [ ] Arabic mode sets RTL document direction and keeps controls usable.
- [ ] Light and dark appearance can be switched.
- [ ] Clock updates without frequent polling.
- [ ] Reduced-motion preference is respected by CSS.

## Known limitations

- No persistent preference storage.
- No real file manager, package manager, terminal, notifications, Wi-Fi, Bluetooth, audio, or power controls.
- No native window management.
- No system bridge.
- The browser timer is only for the preview clock and is not an operating-system service.

## Acceptance rule

Do not connect real host operations until the runtime choice, native bridge protocol, and permission model have been documented and reviewed.
