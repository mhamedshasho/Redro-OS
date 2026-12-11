# Redro XFCE Desktop Defaults

## File manager

Nemo is the default graphical file manager for Redro OS. It is installed alongside XFCE and selected through the XFCE preferred-application helper and the user's XDG MIME associations. Thunar may remain installed as an XFCE dependency or compatibility component; it is not the selected default.

## Icon theme

Redro-Papirus-Dark is the default dark icon theme and Redro-Papirus is selected in light mode. Both inherit the complete upstream Papirus icon set, then add Redro-branded launcher icons and a dedicated red folder icon. Third-party icons remain the original Papirus artwork. The themes are included in both the live profile and native Arch package.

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

## Nemo appearance and workflow

- Nemo inherits Redro's GTK appearance and Papirus-Dark icon theme through XFCE XSettings and the shared Redro appearance helper.
- A first-login XFCE autostart helper applies a curated Nemo preference set when the Nemo GSettings schema is available: list view by default, double-click navigation, local-only thumbnails and directory counts, and a compact location bar.
- Hidden files remain hidden by default. Nemo's native shortcut `Ctrl+H` toggles hidden files without changing the saved default.
- Nemo context actions are installed under `/usr/share/nemo/actions`: open the selected folder in the XFCE terminal, or open Redro Control Center.
- The terminal package is included explicitly so the folder context action does not depend on incidental XFCE group membership.

## Useful Nemo keyboard shortcuts

| Shortcut | Action |
| --- | --- |
| `Ctrl+L` | Enter a location or path |
| `Ctrl+H` | Toggle hidden files |
| `Ctrl+Shift+N` | Create a folder |
| `Alt+Up` | Open the parent folder |
| `Ctrl+1` | Icon view |
| `Ctrl+2` | List view |
| `Ctrl+3` | Compact view |
| `F2` | Rename selected item |
| `Delete` | Move selected item to Trash |
| `Shift+Delete` | Delete permanently (Nemo confirmation applies) |

These are Nemo's standard shortcuts; Redro does not override them. The context actions add workflow integration without replacing Nemo's native keyboard model.

## Validation still required

- Confirm the installed Nemo version exposes each configured GSettings key; the setup helper checks key writability before changing it.
- Confirm both Nemo actions appear and launch their intended targets from a folder context menu.
- Confirm the setup helper runs for a newly created live user and does not interrupt login when Nemo settings are unavailable.
- Verify GTK theme, icon scaling, sidebar and toolbar rendering in both Redro appearance modes and Arabic RTL sessions.

## Redro icon consistency

- XFCE XSettings defaults to `Redro-Papirus-Dark` and the appearance helper switches to `Redro-Papirus` in light mode.
- Both themes inherit the upstream Papirus family to preserve consistent application, MIME, device and status icon coverage.
- Redro-owned launchers use the `redro-logo` and `redro-shell` assets: charcoal base, white mark and Redro red accent.
- A dedicated `folder-redro` icon is available for future Redro-specific folders; generic user folders are not forcibly recolored.
- The icon theme package is copied into the native Arch package as well as the ISO profile.

The icon artwork is source-integrated but still requires visual inspection in a running XFCE session at normal and HiDPI scales, in both appearance modes and RTL.
