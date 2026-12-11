# Redro Appearance System

## Brand palette

| Token | Dark | Light |
|---|---|---|
| Window background | `#171719` | `#f5f5f6` |
| Surface | `#202024` | `#ffffff` |
| Raised surface | `#2b2b30` | `#eeeeF1` |
| Primary text | `#f4f4f5` | `#202024` |
| Secondary text | `#b8b8c0` | `#666670` |
| Red accent | `#d52d3b` | `#c92736` |

## Theme application

The `redro-appearance` command applies the selected mode to the current user:

- GTK 3 applications through `~/.config/gtk-3.0/gtk.css`.
- GTK 4 applications through `~/.config/gtk-4.0/gtk.css`.
- GTK 2 applications through `~/.config/gtkrc-2.0` and the selected Adwaita theme.
- XFCE XSettings, including the GTK theme and Papirus icon variant.
- XFCE panel restart so the panel reloads the updated GTK styling.

The Redro Control Center uses a matching Qt 6 palette and stylesheet. The first-run wizard stores the selected mode and applies the same helper. The helper is installed in the live profile and by the Arch package.

## Theme variants

- Dark: Adwaita-dark + Redro-Papirus-Dark (inherits Papirus-Dark) with Redro red accents.
- Light: Adwaita + Redro-Papirus (inherits Papirus) with Redro red accents.

The icon artwork remains Papirus; Redro controls the accent and surface palette. This avoids claiming a custom recolored icon pack that has not been produced.

## Scope and limitations

GTK applications that honor GTK theme CSS receive the Redro palette. Qt applications outside Redro Control Center may use their own platform theme configuration. XFWM4 titlebar decorations use the installed XFCE window-manager theme and are not recolored by GTK CSS. Applications with hard-coded colors or custom rendering may not follow the desktop palette.

## Hardware validation

This integration is source-level and build-checked. Confirm both modes on real hardware, including GTK 2/3/4 applications, Nemo, XFCE panel and menus, window decorations, notifications, and the Redro Control Center. Verify that the selected mode persists after logout and reboot.

## Icon identity

The Whisker start button and About Redro launcher resolve the `redro-logo` icon from the Redro-Papirus theme. The native Control Center launcher uses `redro-shell`. Both variants inherit the matching upstream Papirus theme, so all standard application, device, MIME and status icons remain consistent with Papirus while Redro's own entry points use the brand palette.
