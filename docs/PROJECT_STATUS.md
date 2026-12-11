# Redro OS — Project Status

Last reviewed: 2026-12-11

## Current development state

Redro OS is under active ISO integration on `main`. CI builds the native Qt desktop package, assembles an Archiso image, validates the ISO output and boot catalog, and uploads a testing artifact only after successful validation. A successful package build or ISO build is not proof of a successful live desktop or completed physical installation.

## Desktop and applications

- XFCE is the actual desktop session.
- Native Qt 6 Redro Control Center with Overview, Applications, Desktop Widgets, Desktop Settings, and Software Updates.
- Redro Dark and Redro Light GTK themes, Papirus icon selection, Redro XFWM defaults, and Redro SVG wallpaper.
- XFCE defaults for Nemo, panel layout, desktop icons, wallpaper, and autostart.
- Conky clock, calendar, and system monitor; show/hide is immediate and reversible, drag positions are tracked, and trusted Conky configuration files can be imported.
- Desktop software bundle includes Firefox, GIMP, VLC, LibreOffice, Thunderbird, MPV, Evince, File Roller, archive tools, Htop, Fastfetch, Git, curl, and wget.
- Welcome screen is launched on first login and explains the installer, Software Update Center, and included applications.

## Welcome and login component decisions

- First-login Welcome uses the existing Redro native Qt application and remains integrated with the XFCE session. It now offers direct actions to open Redro Control Center, launch the installer, or open Nemo.
- Welcome can also be reopened later from the Applications menu through the `Welcome to Redro OS` launcher; this bypasses the first-run-only guard without changing the normal one-time startup behavior.
- This is an intentional compatibility choice: the current project already ships and builds the Redro Qt application, so the welcome flow does not introduce a second toolkit or a parallel onboarding stack.
- Linux Mint Welcome is a useful UX reference, but its APT, python-apt, and Mint-specific integrations are not directly portable to Arch.
- KDE Plasma Welcome is not selected because it is designed for Plasma and pulls in a large Qt/KDE Frameworks dependency set that is unjustified on this XFCE system.
- GNOME Initial Setup is not selected because it is coupled to GNOME/GDM setup flows rather than being a general XFCE post-login welcome.
- Manjaro Hello is not selected because the repository reviewed for it is archived.
- No verified official EndeavourOS Welcome repository was identified in the repository search; no third-party project is being represented as an official component.
- Keep the existing SDDM greeter and its recovery path unchanged for this ISO. SDDM Astronaut is only a future static-theme evaluation candidate; do not activate it until its assets/licences, Qt dependencies, keyboard accessibility, resolution handling, and fallback recovery have been tested.
- No external welcome or greeter project has been vendored into the ISO.

## Software Update Center

- A dedicated Software Updates page is available in the Control Center navigation.
- It runs `checkupdates` from `pacman-contrib` to list package updates from configured Arch repositories.
- It shows the update count and package/version lines, reports up-to-date and error states, and asks for confirmation before opening the package transaction.
- Install uses `sudo pacman -Syu` in XFCE Terminal, so pacman displays transaction details, asks for authorization/confirmation, and reports its own result.
- This is a first functional update-center implementation, not yet equivalent to Linux Mint's full graphical Update Manager.
- No signed production Redro package repository, graphical transaction preview inside the Control Center, changelog feed, automatic background refresh, or rollback service exists yet.

## Installer

- Live desktop provides an Install Redro OS shortcut and application-menu entry.
- Installer currently launches Archinstall's interactive text interface. It is not Calamares or a graphical installer.
- After Archinstall returns with the target mounted at `/mnt`, the wrapper installs the bundled Redro package, enables NetworkManager and SDDM, applies user defaults, and configures the Redro GRUB theme when GRUB is present.
- The Redro package brings the native shell, themes, wallpaper, widget helpers, XFCE defaults, and desktop applications into the installed system.
- The post-install path still requires complete disposable-disk and physical-machine validation.

## Automated checks

- Native workflow: Rust bridge tests, JavaScript transport tests, and Qt 6 desktop build.
- Package workflow: builds the Arch package as an unprivileged user.
- ISO workflow: validates desktop assets, updater and application presence, package dependency coverage, local package repository configuration, ISO generation, checksum, and BIOS/UEFI boot catalog.

CI results must be tied to the exact commit and run URL. Do not mark runtime or installer acceptance items passed based only on compilation.

## Release gate

Do not call the next ISO stable or ready for broad physical installation until:
1. Latest ISO build and checksum validation succeed.
2. BIOS and UEFI boot to the live desktop in repeatable smoke tests.
3. Welcome, themes, wallpaper, Nemo, panel, applications, updater, and widgets are visually checked in XFCE.
4. Archinstall completes on a disposable target and the Redro post-install package applies correctly.
5. The installed system boots from disk and shows first-login Welcome.
6. A controlled physical-hardware test confirms display, network, audio, storage, and reboot behavior.

## Update policy

The ISO is an installation/recovery medium, not the normal update mechanism. The installed system currently updates packages from configured Arch repositories. Redro-owned packages are not yet published through a signed production repository.
