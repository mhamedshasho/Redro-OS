# Redro OS — Project Status

Last reviewed: 2026-12-12

## Current development state

The default `main` branch still represents the previous XFCE-based development image. The project owner has now selected a KDE-only direction. The migration is being implemented on `work/kde-plasma-migration`; it has not yet been merged, built into an ISO, or tested in a live session. Do not treat the migration branch as a completed release.

GitHub Actions are limited to useful build/package/deployment work. The project owner performs all real boot, installation, desktop, and hardware testing.

## KDE migration branch

Source changes currently prepared on `work/kde-plasma-migration`:

- Replace XFCE package selections with KDE Plasma 6, SDDM, Dolphin, Konsole, KWin, Plasma NetworkManager/Audio, and KDE system tools.
- Use Plasma X11 as the initial compatibility session for older graphics hardware and current X11-based Conky widgets.
- Configure SDDM autologin for the temporary live account.
- Set a live-only password for the `redro` account and require password authentication for sudo; passwordless sudo is removed.
- Port the Redro Control Center's settings launchers to KDE KCM modules, System Settings, Dolphin, and Konsole.
- Apply regional wallpapers through `plasma-apply-wallpaperimage`.
- Add a one-time default wallpaper initializer that does not overwrite a completed governorate selection.
- Move Redro Welcome, display initialization, and widget autostart entries to KDE sessions.
- Add Breeze/Papirus defaults, low-effect KWin settings, and a first-login Plasma launcher branding utility that applies the Redro Start logo.
- Replace the old XFCE recovery helper with KDE Plasma shell/KWin recovery commands.
- Set Dolphin as the default directory handler.

These are source changes only. Package resolution, ISO creation, live desktop behavior, widget positioning, installer flow, and hardware compatibility remain unverified.

## Desktop and applications

- Target desktop: KDE Plasma 6 only. XFCE is not part of the target package set.
- Display manager: SDDM.
- File manager: Dolphin.
- Terminal: Konsole.
- Window manager: KWin.
- Native Qt 6 Redro Control Center: Overview, Applications, Desktop Widgets, categorized System Settings, and Software Updates.
- Appearance direction: Redro charcoal/crimson identity, Breeze foundation, Papirus icons, and original Redro artwork.
- Widgets: Conky clock, calendar, and system monitor. Their movement and position persistence must be re-verified under KWin.
- Welcome: custom native Qt first-login experience, including governorate selection and installer shortcuts.
- Regional wallpapers: 10 governorates have dedicated photographs; Rural Damascus, Idlib, Daraa, and As-Suwayda currently use the Redro default until their images are added.

## Live user and authentication

- Username: `redro`.
- Temporary live password: `redro`.
- Sudo requires the live password; no passwordless sudo rule is installed.
- The live password is not copied into an installed system.
- KDE Polkit authentication is provided by the KDE agent.

The shared live password is intended only for the temporary live environment. It must not be reused as an installed-system account password.

## Control Center

- The Qt Control Center is a normal desktop application and is separate from the Plasma session manager.
- System Settings shortcuts now target KDE KCM modules and native KDE tools.
- Software Update Center uses `checkupdates` to list repository updates and opens Konsole for the confirmed `sudo pacman -Syu` transaction.
- Accounts and Privacy/Security areas must continue to disclose missing integrations rather than presenting fake switches.
- Some process calls remain synchronous and may make the window appear unresponsive; asynchronous execution remains a follow-up.

## Welcome and first login

- Redro uses its own native Qt Welcome rather than the generic Plasma Welcome, because the Redro flow integrates regional wallpaper selection, the installer, and Redro-specific setup.
- The Welcome application can be reopened from the Applications menu.
- KDE's own SDDM greeter remains the login manager; the live session is configured for automatic login.

## Installer

- The live installer currently launches Archinstall's interactive text interface. It is not a graphical installer.
- After Archinstall returns with the target mounted at `/mnt`, the wrapper installs the bundled Redro package, enables NetworkManager and SDDM, applies user defaults, and configures the Redro GRUB theme when GRUB is present.
- The installer must be validated on a disposable target before any physical installation is recommended.

## Build and deployment

- The current ISO workflow builds the native Qt application, prepares a local package repository, and creates an experimental Archiso image.
- The workflow cleanup must preserve the Redro package's KDE defaults and helper utilities.
- The KDE migration branch has not yet produced a build artifact.
- A successful ISO build proves image assembly only; it does not prove that SDDM, Plasma, graphics, widgets, installation, or hardware work.

## Release gate

Do not call a development ISO stable or ready for broad physical installation until the project owner has completed and reported:

1. BIOS and UEFI boot to the SDDM/Plasma live desktop.
2. Live account authentication and sudo prompts work.
3. Welcome, regional wallpaper selection, launcher branding, Dolphin, Konsole, panel, applications, updater, and widgets are visually checked.
4. Archinstall completes on a disposable target and the Redro post-install package applies correctly.
5. The installed system boots from disk and shows first-login Welcome.
6. Display, network, audio, storage, sleep, and reboot behavior are verified on representative hardware.

## Update policy

The ISO is an installation/recovery medium, not the normal update mechanism. The installed system updates packages from configured Arch repositories. Redro-owned packages are not yet published through a signed production repository.
