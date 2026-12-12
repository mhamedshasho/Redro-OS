# KDE Plasma desktop defaults

Redro OS uses KDE Plasma 6 as its only desktop environment.

## Session

- Display manager: SDDM.
- Live session: Plasma X11 session, selected explicitly for compatibility with older graphics hardware and the current Conky widget positioning tools.
- Installed session: SDDM with Plasma X11 available; the user may select another installed Plasma session.
- File manager: Dolphin.
- Terminal: Konsole.
- Authentication agent: KDE Polkit authentication agent.

## Low-resource defaults

- KWin compositing is disabled by default to reduce GPU load and improve compatibility with older adapters.
- Plasma animation duration is reduced.
- Blur, contrast, fade, and slide effects are disabled.
- Two virtual desktops are configured.
- Breeze Dark and Papirus Dark provide the initial visual baseline; Redro's own colors, artwork, and icons are layered on top.

## Live user

- Username: `redro`.
- Live-only password: `redro`.
- The live user is an administrator through the wheel group and sudo.
- Sudo requires the live password; no passwordless sudo rule is installed.
- The live password is not copied into an installed system by the installer.

## Replacing the desktop

XFCE, its session manager, panel, window manager, settings daemon, terminal, and file manager are not part of the target package set. KDE Plasma components own session startup, window management, panels, settings, and file management.
