# Redro Desktop Prototype

This folder contains the visual HTML/CSS/JavaScript desktop concept for Redro OS.

## Run

Open `index.html` in a modern desktop browser. No build step or installation is required for this UI-only preview.

## Included in this prototype

- Redro dark red-and-black desktop composition.
- Top system bar with clock, date, status glyphs, and language control.
- Desktop shortcuts and a pinned bottom dock.
- Application launcher with categories and live search.
- Independent application windows for Files, Store, Terminal, Settings, browser, office, image viewer, and Redro AI previews.
- Window focus, minimize, maximize, close, drag, resize, and taskbar-based switching.
- Two virtual workspaces with independent application-window placement.
- User-selectable desktop wallpaper and customizable text or image branding, saved locally in the browser profile.
- User-selectable accent color presets and desktop icon scaling, persisted locally.
- Save, apply, overwrite, and delete up to 12 named desktop theme profiles, including wallpaper and logo selections.
- Appearance persistence and theme-profile logic are isolated in `appearance.js`, loaded before the desktop controller.
- Image type and size validation, localized save-error feedback, and a reset action that clears both saved branding and file-picker selections.
- Workspace switching from the dock; taskbar selection jumps to the workspace containing that app.
- Keyboard workspace switching with `Ctrl+Alt+Left` and `Ctrl+Alt+Right`.
- GitHub Actions checks JavaScript syntax for the desktop shell and native bridge.
- Home file-manager window mockup.
- Resource widgets with illustrative, non-live values.
- Application preview states for Files, Store, Terminal, Settings, browser, office, and image viewer.
- No AI assistant, AI preview, or AI background service in the first-release desktop.
- Arabic/English interface direction and labels.
- Responsive layout for narrow screens.
- Keyboard shortcuts: `Ctrl+K` opens the launcher; `Escape` closes overlays.

## Important limitations

This is a visual prototype, not a functioning Linux desktop environment. Resource values are illustrative. The file manager does not access real files. The launcher does not start host applications. Power, network, audio, Bluetooth, terminal, and system settings are not connected.

The native GTK/WebKitGTK host and the constrained system bridge are separate future milestones. See [the system bridge contract](../../docs/SYSTEM_BRIDGE.md).
