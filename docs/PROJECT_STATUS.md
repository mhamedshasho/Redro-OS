# Redro OS — Project Status

Last reviewed: 2026-12-11

## Current development state

The project is back in active ISO integration on `main`. The current pipeline builds the native Redro package, stages it in a temporary local Arch repository, builds an Archiso image, validates the ISO output and BIOS/UEFI boot catalog, and uploads a testing artifact. A successful package build or ISO build is not proof of a successful live desktop or a completed installation.

## Implemented in the current source

- XFCE is the real desktop session; the browser-based desktop remains a prototype only.
- Native Qt 6 `redro-shell` Control Center with system overview, application catalog, desktop settings, theme selection, widget controls, and a package-update terminal action.
- Redro Dark and Redro Light GTK 3 themes, Papirus icon selection, Redro XFWM defaults, and a new Redro SVG wallpaper.
- XFCE defaults for Nemo, panel layout, desktop icons, wallpaper, and autostart.
- Three Conky widgets: clock, calendar, and system monitor. Their positions are tracked after dragging; show/hide acts immediately and can be reversed.
- Add more widgets imports a Conky configuration file and registers it for startup.
- Redro Welcome is launched on first login for the live account and is packaged into `/etc/skel` for newly installed users.
- Live desktop includes an Install Redro OS desktop shortcut and application-menu entry.
- Installer currently uses Archinstall's interactive text interface. After Archinstall completes with the target still mounted at `/mnt`, the wrapper installs the bundled Redro package, enables NetworkManager and SDDM, applies Redro user defaults, and configures the Redro GRUB theme when GRUB is present.
- The Redro package carries the native shell, GTK themes, wallpaper, GRUB theme, widget helpers, and XFCE user defaults into the installed system.
- The Control Center's update action invokes `sudo pacman -Syu` in a terminal. It updates configured Arch repositories only.

## Important limitations

- The installer is **not Calamares** and is not a graphical installer. It is an Archinstall TUI with a Redro post-install step.
- The post-install wrapper depends on Archinstall leaving the completed target mounted at `/mnt`. This needs end-to-end testing before claiming installation reliability.
- No physical-machine installation has been performed by CI. Hardware compatibility, bootloader behavior on real firmware, Wi-Fi, graphics, audio, suspend, and storage must be checked on supported hardware.
- The ISO workflow validates the boot catalog, not a full successful BIOS/UEFI desktop boot unless a separate VM boot test is recorded.
- The current updater is a temporary package-manager entry point. There is no signed Redro package repository, graphical transaction preview, changelog feed, or dedicated privileged update service.
- Arabic translation and complete RTL review remain incomplete.
- Redro Control Center and widget behavior still require interactive XFCE runtime verification.

## Automated checks

The native workflow runs Rust bridge tests, JavaScript transport tests, and a Qt 6 build. The Arch package workflow builds the package as an unprivileged user. The ISO workflow checks live setup, assets, package assembly, ISO generation, checksum, and BIOS/UEFI boot catalog.

CI results must be tied to the exact commit and run URL. Do not mark runtime or installer acceptance items passed based only on compilation.

## Release gate

Do not call the next ISO stable or ready for broad physical installation until:
1. The current ISO build and checksum validation succeed.
2. BIOS and UEFI boot to the live desktop in a repeatable smoke test.
3. Welcome, themes, wallpaper, Nemo, panel, and widgets are visually checked in XFCE.
4. Archinstall completes on a disposable target and the Redro post-install package applies correctly.
5. The installed system boots from disk, shows the first-login Welcome, and starts the Redro desktop.
6. A controlled physical-hardware test confirms display, network, audio, storage, and reboot behavior.

## Update policy

The ISO is an installation/recovery medium, not the normal update mechanism. The installed system currently uses the configured Arch package repositories. Redro-owned packages are not yet published through a signed production repository.
