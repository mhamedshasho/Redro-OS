# Redro OS — Known Problems

Last reviewed: 2026-12-11

## Installer and installation

- The visible installer entry launches Archinstall's interactive text interface; a graphical Calamares installer is not integrated.
- The Redro post-install wrapper expects the completed target to remain mounted at `/mnt`. This behavior has not yet been validated through a complete install.
- The bundled Redro package is applied after Archinstall and is intended to add the Qt shell, XFCE defaults, Redro themes, wallpaper, widgets, and GRUB theme.
- No real physical-machine installation has been completed or verified by CI.
- Disk selection, partitioning, encryption, dual-boot behavior, BIOS installation, and recovery must be tested separately. Never infer success from the package or ISO build alone.

## Desktop appearance

- Redro Dark and Redro Light GTK themes, Papirus icon switching, XFWM defaults, Redro wallpaper, Nemo defaults, and a Redro panel profile are staged in the source.
- The wallpaper is configured in XFCE defaults and in the live-session setup, but monitor-specific XFCE property paths may differ across hardware and need runtime testing.
- GRUB theme files are installed by the Redro package and applied by the post-install wrapper only when a GRUB installation is detected. systemd-boot and Syslinux use their own menu configurations.
- Arabic translation and full RTL review are incomplete.

## Widgets

- Clock, calendar, and system monitor use Conky.
- Dragged widget positions are saved by a helper that observes X11 window geometry; this needs interactive testing across display scaling, multiple monitors, logout, and restart.
- Show/hide starts or stops the widget immediately and updates its autostart entry.
- Custom widget import supports Conky `.conf` and `.conky` files. Third-party configurations may contain unsupported Conky syntax or expensive commands; import only trusted configurations.

## Control Center and updates

- The native Qt 6 Control Center compiles in CI, but interactive runtime behavior has not been validated on physical hardware.
- The update action runs `sudo pacman -Syu` in a terminal. It updates the configured Arch repositories; there is no signed Redro repository, graphical transaction preview, or changelog service yet.
- Audio/network quick actions depend on their respective XFCE tools being installed.
- Battery status is available only when the kernel exposes a battery under `/sys/class/power_supply`.

## Release status

- A successful CI build does not prove a successful install or physical-hardware compatibility.
- Do not label the next ISO stable until BIOS/UEFI boot, live desktop, installer post-install, first installed boot, and hardware checks pass.
