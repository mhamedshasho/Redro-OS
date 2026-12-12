# Redro OS — Known Problems

Last reviewed: 2026-12-11

## Desktop recovery

- A Redro Desktop Recovery launcher is now included in the source profile and package. It attempts to restart the KDE Plasma panel, replace the KDE Plasma window manager, and reload/start the desktop manager without logging out.
- This is a manual recovery aid, not an automatic crash supervisor. It has not yet been exercised in a live desktop or on physical hardware.
- The Qt Control Center is a separate application process launched through the Applications menu. If it exits, the user should be able to reopen it while KDE Plasma remains running; this behavior still needs live-session verification.
- Recovery commands depend on the corresponding KDE Plasma processes and an active graphical session. A complete X server/session failure still requires logging in again or using a TTY.

## Installer and installation

- The visible installer entry launches Archinstall's interactive text interface; a graphical Calamares installer is not integrated.
- The Redro post-install wrapper expects the completed target to remain mounted at `/mnt`. This behavior has not yet been validated through a complete install.
- The bundled Redro package is applied after Archinstall and is intended to add the Qt shell, KDE Plasma defaults, Redro themes, wallpaper, widgets, and GRUB theme.
- No real physical-machine installation has been completed or verified by CI.
- Disk selection, partitioning, encryption, dual-boot behavior, BIOS installation, and recovery must be tested separately. Never infer success from the package or ISO build alone.

## Desktop appearance

- Redro Dark and Redro Light GTK themes, Papirus icon switching, KWin defaults, Redro wallpaper, Dolphin defaults, and a Redro panel profile are staged in the source.
- The wallpaper is configured in KDE Plasma defaults and in the live-session setup, but monitor-specific KDE Plasma property paths may differ across hardware and need runtime testing.
- GRUB theme files are installed by the Redro package and applied by the post-install wrapper only when a GRUB installation is detected. systemd-boot and Syslinux use their own menu configurations.
- Arabic translation and full RTL review are incomplete.

## Widgets

- Clock, calendar, and system monitor use the native Qt redro-widget executable.
- Dragged widget positions are saved by a helper that observes X11 window geometry; this needs interactive testing across display scaling, multiple monitors, logout, and restart.
- Show/hide starts or stops the widget immediately and updates its autostart entry.
- Custom widget configuration import is intentionally not supported. The native widgets expose a fixed, reviewed set of system views and do not execute third-party configuration files.

## Control Center and updates

- The native Qt 6 Control Center compiles in CI, but interactive runtime behavior has not been validated on physical hardware.
- The update action runs `sudo pacman -Syu` in a terminal. Before launch, the UI checks for `/var/lib/pacman/db.lck`, verifies `sudo` and `pacman` are available, and checks that root storage is ready.
- It updates the configured Arch repositories; there is no signed Redro repository, graphical transaction preview, or changelog service yet. The new preflight path is source-level only until the project owner tries it.
- Some system-information and update checks currently use synchronous process waits; slow commands or repositories can temporarily make the Control Center appear unresponsive. This needs asynchronous process handling and live testing.
- Audio/network quick actions depend on their respective KDE Plasma tools being installed.
- Battery status is available only when the kernel exposes a battery under `/sys/class/power_supply`.

## Release status

- A successful CI build does not prove a successful install or physical-hardware compatibility.
- Do not label the next ISO stable until BIOS/UEFI boot, live desktop, installer post-install, first installed boot, and hardware checks pass.
