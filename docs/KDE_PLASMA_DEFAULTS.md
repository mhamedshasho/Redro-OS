# Redro OS — KDE Plasma Desktop Defaults

## Desktop ownership

KDE Plasma remains responsible for the desktop session, panel, window manager, workspaces, and settings. Redro Control Center and Welcome are native Qt 6 applications that run as normal user-session applications.

## File manager

Dolphin is the intended default graphical file manager. The live profile configures XDG MIME associations and KDE Plasma preferred-application settings for Dolphin. Thunar may remain installed as an KDE Plasma dependency or compatibility component; its presence does not make it the selected default.

Validation still required:
- Confirm dolphin.desktop is present in the installed system.
- Confirm inode/directory resolves to Dolphin for newly created and existing users.
- Confirm Control Center and Welcome shortcuts launch Dolphin.
- Test opening folders, file chooser workflows, removable media, and Arabic filenames.
- Verify any KDE Plasma plugin that depends on Thunar remains functional.

## Appearance and icons

Redro Dark/Light GTK themes, Papirus icon selection, XFWM defaults, and Redro wallpaper are configured in the project. Verify both themes in a running KDE Plasma session; do not infer correct icon coverage or scaling from package presence.

## Widgets

The desktop uses Conky for clock, calendar, and system-monitor widgets. Verify independent startup, show/hide, position tracking, persistence, and resource use on actual hardware. Imported third-party configurations must be treated as untrusted input and tested for expensive commands or unsupported syntax.

## Display behavior

The project includes display initialization based on connected display modes. It must not force a universal fixed resolution. Verify startup, hot-plug, scaling, primary-display changes, and recovery from an unusable layout on VM and physical displays.

## Validation status

This document describes intended defaults and source configuration. It is not evidence that the ISO has booted successfully or that these defaults have passed runtime testing.
