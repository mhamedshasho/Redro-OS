# Redro XFCE Desktop Defaults

## File manager

Nemo is the default graphical file manager for Redro OS. It is installed alongside XFCE and selected through the XFCE preferred-application helper and the user's XDG MIME associations. Thunar may remain installed as an XFCE dependency or compatibility component; it is not the selected default.

## Icon theme

Papirus-Dark is the default icon theme. The theme is selected through XFCE XSettings and packaged with the live profile. Redro's charcoal surfaces and red accent remain part of the GTK/window theme; Papirus-Dark supplies the icon artwork. A custom recolored Papirus variant is not claimed to exist until its assets and licensing are verified.

## Compatibility

- XFCE remains the desktop environment and owns the session, panel, window manager, and settings.
- Nemo is a GTK file manager and runs as a normal XFCE application; it does not replace XFCE components.
- Existing Thunar-dependent XFCE plugins may continue to use Thunar if installed. Redro's default folder-opening association points to Nemo.
- No WebKit runtime or browser desktop is introduced by this change.

## Validation still required

- Confirm `nemo` and `papirus-icon-theme` resolve from the configured Arch repositories in a clean package build.
- Confirm `nemo.desktop` is present after installation.
- Confirm the Control Center's file-manager shortcut launches Nemo.
- Confirm XFCE's preferred file manager and `inode/directory` association resolve to Nemo for a newly created live user.
- Verify opening folders from the desktop, file chooser, and removable media.
- Verify Thunar-dependent plugins remain functional or are removed deliberately in a later reviewed change.
- Verify icon rendering at common display scales and in Arabic RTL sessions.

This configuration is source-level integration only. It is not evidence of a boot-tested ISO.
