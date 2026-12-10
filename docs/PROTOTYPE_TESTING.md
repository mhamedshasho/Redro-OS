# Desktop Prototype Test Plan

## Purpose

Validate the browser-based desktop interaction model before connecting it to Linux. This is a UI prototype only; it does not manage host files, launch native programs, or change operating-system settings.

## Run locally

Open `desktop/prototype/index.html` in a modern browser. No package installation, network service, or build step is required for this prototype.

## Manual checks

- [ ] Desktop renders at 320 px, 768 px, and desktop widths.
- [ ] Launcher opens and closes from the top brand and dock logo.
- [ ] Launcher search filters application tiles while typing.
- [ ] Each launcher category filters the expected applications.
- [ ] Escape closes the launcher and application window.
- [ ] Ctrl+K opens the launcher.
- [ ] Files, Store, Terminal, Browser, Office, Image Viewer, and Redro AI show honest preview-only states.
- [ ] Settings opens from the launcher and can be closed and reopened.
- [x] Power, Lock, Restart, and Shut Down open an explicit visual preview overlay without claiming native system control.
- [x] Changing language inside Settings updates labels and preserves the Settings controls.
- [ ] Switching language repeatedly between English and Arabic continues to work.
- [ ] Arabic mode sets RTL document direction and keeps controls usable.
- [ ] Light and dark appearance can be switched.
- [x] Settings offers Redro Eclipse, Midnight Citadel, and Ember Mist built-in wallpapers with visual preview cards.
- [x] Selecting a built-in wallpaper changes the desktop immediately and persists it in local storage.
- [x] The custom wallpaper upload control remains available and clears the selected built-in preset.
- [ ] Opening another app after Settings does not leave a broken or empty window.
- [ ] Clock updates without frequent polling.
- [ ] Reduced-motion preference is respected by CSS.
- [ ] Mobile title bars capture touch dragging without scrolling the desktop page.
- [ ] Mobile windows stay inside the workspace bounds and cascade without covering the dock controls.
- [ ] Mobile resize handles remain reachable and use pointer capture to avoid stuck interactions.
- [x] Multiple windows can be focused, minimized, restored, and closed from the dock in the desktop browser test.
- [x] Workspace switching hides windows from the inactive workspace in the desktop browser test.

## Verification notes

- Static checks: JavaScript syntax, source/docs synchronization, and whitespace checks passed.
- Browser test: the forwarded preview was loaded at 1280×1100; Arabic Settings labels were visible and the Midnight Citadel preset changed the wallpaper immediately with a confirmation toast.
- Browser test: the built-in preset was read back from local storage after selection.
- Browser test: the visual wallpaper cards displayed localized names and the Citadel card became active after selection.
- Browser test: switching Settings from English to Arabic preserved the language selector, wallpaper selector, upload control, and appearance controls.
- Browser test: the Power button opened the localized visual session overlay and its Close preview action dismissed it.
- Not yet tested: real touch gestures, a physical narrow viewport, and selecting a local image file through the upload control.

## Known limitations

- Preferences are persisted locally in the browser; native host settings are not persisted yet.
- No real file manager, package manager, terminal, notifications, Wi-Fi, Bluetooth, audio, or power controls.
- No native window management.
- No system bridge.
- Resource widget values are illustrative, not live hardware measurements.
- The browser timer is only for the preview clock and is not an operating-system service.

## Acceptance rule

Do not connect real host operations until the runtime choice, native bridge protocol, and permission model have been documented and reviewed.
