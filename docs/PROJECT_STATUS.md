# Redro OS — Project Status

Last reviewed: 2026-12-12

## Current development state

Redro OS is under active source development on `main`. Experimental x86_64 ISO builds are enabled for project-owner evaluation; stable release publishing remains gated on native frontend/backend completion and owner-reported real-world acceptance. GitHub Actions are limited to useful build/package/deployment work; automated test, VM boot, installer-audit, and validation workflows have been removed at the project owner's request. The project owner performs all real boot, installation, desktop, and hardware testing.

## Desktop and applications

- KDE Plasma is the actual desktop session.
- Native Qt 6 Redro Control Center with Overview, Applications, Desktop Widgets, searchable categorized System Settings, and Software Updates. System Settings now groups available KDE Plasma tools under Windows-Settings-style categories and includes search; Accounts and Privacy/Security explicitly disclose missing integration. This is a first navigation and launch integration step, not full parity or runtime-verified behavior.
- Redro Dark and Redro Light GTK themes, native KDE color-scheme files, GTK 3/4 appearance preferences, Papirus icon selection, Redro KWin defaults, and Redro SVG wallpaper.
- Control Center Personalization now provides a native gallery for installed Redro/KDE wallpapers and custom image selection; live-session verification remains open.
- KDE Plasma defaults for Dolphin, the Redro Start logo, panel layout, desktop icons, wallpaper, and autostart. Live-user provisioning copies the complete `/etc/skel` tree into the live account. The 2026.5 Development ISO built successfully from commit `da1cd72`; the latest rebuilt ISO after release-publisher changes is in progress.
- Native Qt clock, calendar, and system-monitor widgets; show/hide is immediate and reversible, and drag positions are stored per widget in QSettings. Third-party widget configuration import is intentionally not supported.
- Desktop software bundle includes Firefox, GIMP, VLC, LibreOffice, Thunderbird, MPV, Evince, File Roller, archive tools, Htop, Fastfetch, Git, curl, and wget. Wine and Bottles are planned as optional user-installed components and are not in the default ISO.
- First-login setup offers all 14 Syrian governorates and an outside-Syria Redro default. Ten governorates have dedicated photographs; Rural Damascus, Idlib, Daraa, and As-Suwayda currently use the Redro default until their images are added.
- Welcome screen is launched on first login and explains the installer, Software Update Center, and included applications. The live user's desktop receives an installer shortcut from a dedicated package path; the installed system does not inherit that live-only shortcut.

## Desktop crash and recovery work

- Repository inspection confirms that the Qt Control Center is launched as a normal desktop application process through its own desktop entry. It is not the KDE Plasma session manager, so a Control Center process exit should not itself log out the KDE Plasma session.
- Added a Redro Desktop Recovery command and Applications-menu launcher. It attempts to restart the KDE Plasma panel, replace the KDE Plasma window manager, and reload or start KDE Plasma desktop management without intentionally ending the user session.
- The helper and launcher are part of the Redro package source.
- This is a source-level recovery path only. No controlled live-session crash/restart test has yet been run; do not mark C1 accepted until panel/window-manager/desktop recovery and Control Center relaunch are exercised in a live KDE Plasma session.
- Some system status actions still use synchronous waits, but the Software Update Center no longer blocks the UI while checking repositories; it uses a two-minute timeout and reports failure states explicitly.

## Welcome and login component decisions

- First-login Welcome uses the existing Redro native Qt application and remains integrated with the KDE Plasma session. It offers direct actions to open Redro Control Center, launch the installer, or open Dolphin.
- Welcome can also be reopened later from the Applications menu through the `Welcome to Redro OS` launcher; this bypasses the first-run-only guard without changing normal one-time startup behavior.
- Linux Mint Welcome is a useful UX reference, but its APT, python-apt, and Mint-specific integrations are not directly portable to Arch.
- KDE Plasma Welcome is not selected because it is designed for Plasma and pulls in a large Qt/KDE Frameworks dependency set that is unjustified on this KDE Plasma system.
- GNOME Initial Setup is not selected because it is coupled to GNOME/GDM setup flows rather than being a general KDE Plasma post-login welcome.
- Manjaro Hello is not selected because the repository reviewed for it is archived.
- Keep the existing SDDM greeter and its recovery path unchanged for this ISO. No external welcome or greeter project has been vendored into the ISO.

## Software Update Center

- A dedicated Software Updates page is available in the Control Center navigation.
- It runs `checkupdates` from `pacman-contrib` asynchronously to list package updates from configured Arch repositories without blocking the Control Center.
- It shows readable installed-to-candidate version lines, update count, last-check time, up-to-date and error states, and asks for confirmation before opening the package transaction.
- Before launching an update, the UI now checks for an existing pacman database lock, verifies that `sudo` and `pacman` are available, and confirms that root storage is ready. This is source-level implementation; the project owner will verify it in the live desktop.
- Install uses `sudo pacman -Syu` in KDE Plasma Terminal, so pacman displays transaction details, asks for authorization/confirmation, and reports its own result.
- This is a first functional update-center implementation, not yet equivalent to Linux Mint's full graphical Update Manager.
- No signed production Redro package repository, graphical transaction preview, changelog feed, automatic background refresh, or rollback service exists yet.

## Installer

- Live desktop provides an Install Redro OS shortcut and application-menu entry. The live provisioning service copies the complete Redro skeleton and then installs the live-only desktop shortcut; the desktop-entry command quoting has been corrected.
- Installer currently launches Archinstall's interactive text interface. It is not a graphical installer.
- After Archinstall returns with the target mounted at `/mnt`, the wrapper installs the bundled Redro package, enables NetworkManager and SDDM, applies user defaults, and configures the Redro GRUB theme when GRUB is present.
- The post-install path still requires complete disposable-disk and physical-machine validation.

## Build and deployment automation

- Native workflow: builds the Qt 6 desktop application; it does not run tests.
- First ISO build attempt `48871059554` stopped during the native package compile because of an ambiguous Qt `QList::append` initializer in System Settings. Fixed in commit `1336294`; the next build is running. No ISO artifact was produced by the failed attempt.
- Package workflow: builds the Arch package as an unprivileged user.
- Pages workflow: copies the root homepage into the deployed `docs/` site, synchronizes the browser desktop preview, and deploys the website; root `index.html` changes now trigger deployment. It does not run validation/test commands.
- The homepage and download center display the 2026.5 milestone and select the newest release carrying an ISO, including multipart ISO assets, checksum files, reassembly instructions, and build metadata.
- Automated test, VM boot, installer-audit, prototype-check, and Rust-test workflows have been removed at the project owner's request. CI performs build/package/deployment work only; the owner performs real boot, installation, desktop, and hardware testing.
- Main commit `da1cd72` passed the native Qt build, Arch package build, and Archiso build. The resulting `redro-os-2026.5-development-x86_64` Actions artifact is approximately 2.56 GB and has SHA-256 `62581687cdd126fde06b217bc40f3e0bae2323a5ce4feaa7f491648b319423da`. This is build evidence only, not runtime acceptance.
- The first attempt to publish that ISO as one GitHub Release asset failed because GitHub rejects individual release assets larger than 2 GiB. The publisher was updated to split the ISO into 1,800 MiB parts, publish part checksums and reassembly instructions, and repair an existing prerelease rather than skipping it. This updated publisher is merged; a fresh main-branch ISO build is running to exercise it.
- Native Qt build, Arch package build, and ISO build succeeded for commit `da1cd72`. No physical-hardware, live-session, or installation test is claimed.

## Release gate

Do not call a development ISO stable or ready for broad physical installation until the project owner has completed and reported:
1. BIOS and UEFI boot to the live desktop.
2. Welcome, themes, wallpaper, Dolphin, panel, applications, updater, and widgets are visually checked in KDE Plasma.
3. Archinstall completes on a disposable target and the Redro post-install package applies correctly.
4. The installed system boots from disk and shows first-login Welcome.
5. A controlled physical-hardware test confirms display, network, audio, storage, and reboot behavior.

## Update policy

The ISO is an installation/recovery medium, not the normal update mechanism. The installed system currently updates packages from configured Arch repositories. Redro-owned packages are not yet published through a signed production repository.
