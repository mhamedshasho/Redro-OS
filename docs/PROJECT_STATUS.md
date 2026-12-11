# Redro OS — Project Status

Last reviewed: 2026-12-11

## Current development state

Redro OS is under active ISO integration on `main`. CI builds the native Qt desktop package, assembles an Archiso image, validates the ISO output and boot catalog, and uploads a testing artifact only after successful validation. A successful package build or ISO build is not proof of correct live-session behavior or a completed physical installation.

## Desktop and applications

- XFCE is the actual desktop session.
- Native Qt 6 Redro Control Center with Overview, Applications, Desktop Widgets, searchable categorized System Settings, and Software Updates. System Settings now groups available XFCE tools under Windows-Settings-style categories and includes search; Accounts and Privacy/Security explicitly disclose missing integration. This is a first navigation and launch integration step, not full parity or runtime-verified behavior.
- Redro Dark and Redro Light GTK themes, Papirus icon selection, Redro XFWM defaults, and Redro SVG wallpaper.
- XFCE defaults for Nemo, panel layout, desktop icons, wallpaper, and autostart.
- Conky clock, calendar, and system monitor; show/hide is immediate and reversible, drag positions are tracked, and trusted Conky configuration files can be imported.
- Desktop software bundle includes Firefox, GIMP, VLC, LibreOffice, Thunderbird, MPV, Evince, File Roller, archive tools, Htop, Fastfetch, Git, curl, and wget. Wine and Bottles are planned as optional user-installed components and are not in the default ISO.
- Welcome screen is launched on first login and explains the installer, Software Update Center, and included applications.

## Desktop crash and recovery work

- Repository inspection confirms that the Qt Control Center is launched as a normal desktop application process through its own desktop entry. It is not the XFCE session manager, so a Control Center process exit should not itself log out the XFCE session.
- Added a Redro Desktop Recovery command and Applications-menu launcher. It attempts to restart the XFCE panel, replace the XFCE window manager, and reload or start XFCE desktop management without intentionally ending the user session.
- Added shell syntax and package-content checks to the ISO workflow for the recovery helper and launcher.
- This is a source-level recovery path only. No controlled live-session crash/restart test has yet been run; do not mark C1 accepted until panel/window-manager/desktop recovery and Control Center relaunch are exercised in a live XFCE session.
- The Control Center still contains synchronous process waits for some system status and update operations. Slow commands may make its window appear frozen; asynchronous handling remains a follow-up item.

## Welcome and login component decisions

- First-login Welcome uses the existing Redro native Qt application and remains integrated with the XFCE session. It offers direct actions to open Redro Control Center, launch the installer, or open Nemo.
- Welcome can also be reopened later from the Applications menu through the `Welcome to Redro OS` launcher; this bypasses the first-run-only guard without changing normal one-time startup behavior.
- Linux Mint Welcome is a useful UX reference, but its APT, python-apt, and Mint-specific integrations are not directly portable to Arch.
- KDE Plasma Welcome is not selected because it is designed for Plasma and pulls in a large Qt/KDE Frameworks dependency set that is unjustified on this XFCE system.
- GNOME Initial Setup is not selected because it is coupled to GNOME/GDM setup flows rather than being a general XFCE post-login welcome.
- Manjaro Hello is not selected because the repository reviewed for it is archived.
- Keep the existing SDDM greeter and its recovery path unchanged for this ISO. No external welcome or greeter project has been vendored into the ISO.

## Software Update Center

- A dedicated Software Updates page is available in the Control Center navigation.
- It runs `checkupdates` from `pacman-contrib` to list package updates from configured Arch repositories.
- It shows the update count and package/version lines, reports up-to-date and error states, and asks for confirmation before opening the package transaction.
- Install uses `sudo pacman -Syu` in XFCE Terminal, so pacman displays transaction details, asks for authorization/confirmation, and reports its own result.
- This is a first functional update-center implementation, not yet equivalent to Linux Mint's full graphical Update Manager.
- No signed production Redro package repository, graphical transaction preview, changelog feed, automatic background refresh, or rollback service exists yet.

## Installer

- Live desktop provides an Install Redro OS shortcut and application-menu entry.
- Installer currently launches Archinstall's interactive text interface. It is not a graphical installer.
- After Archinstall returns with the target mounted at `/mnt`, the wrapper installs the bundled Redro package, enables NetworkManager and SDDM, applies user defaults, and configures the Redro GRUB theme when GRUB is present.
- The post-install path still requires complete disposable-disk and physical-machine validation.

## Automated checks

- Native workflow: Rust bridge tests, JavaScript transport tests, and Qt 6 desktop build.
- Package workflow: builds the Arch package as an unprivileged user.
- ISO workflow: validates desktop assets, updater and application presence, package dependency coverage, local package repository configuration, ISO generation, checksum, and BIOS/UEFI boot catalog. It now also checks the recovery helper syntax and confirms the helper and launcher are included in the package.
- CI results must be tied to the exact commit and run URL. Do not mark runtime or installer acceptance items passed based only on compilation.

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
