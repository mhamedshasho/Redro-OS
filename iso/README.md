# Redro live ISO profile

This profile builds the experimental x86_64 REDRO OS live environment. It uses XFCE as the real desktop, Nemo as the default file manager, Conky desktop widgets, and the native Qt 6 Redro Control Center and first-run Welcome screen.

## Desktop defaults

- XFCE session with a Redro bottom panel: application menu, task list, system tray, clock, and session actions.
- Nemo is the default directory handler in both system and new-user MIME defaults. Thunar may remain installed as an XFCE dependency, but Redro launchers and preferred-app settings open Nemo.
- Papirus-Dark icons and Redro dark desktop defaults.
- Three independent movable Conky widgets: clock, calendar, and system monitor.
- The Control Center widget manager can enable widgets and restore a closed widget immediately with Show now.
- The display initialization script asks XRandR to use the preferred mode of the connected primary display. It does not force a fixed resolution.
- The native Redro Welcome screen is installed system-wide through the Redro package and appears on first login in both the live session and package-based installed systems. Closing it with Get started records completion for that user; run redro-welcome --show to open it again.

## Live session

- Archiso BIOS and UEFI boot entries.
- Dedicated unprivileged redro live account, prepared before tty1 autologin.
- XFCE starts through startx and a D-Bus session.
- The live account receives the /etc/skel desktop defaults, including when the account already exists.
- NetworkManager and zram configuration.

## Installer status

There is currently no graphical disk installer in this image. The live desktop is for evaluation and recovery work only. Do not treat it as an installer or stable daily-use release until the installer and runtime test gates are complete.

## Build locally

From an Arch Linux checkout of the development branch:

```bash
sudo pacman -S --needed archiso base-devel git cmake ninja gcc pkgconf qt6-base glib2 zram-generator pacman-contrib syslinux xorriso
git checkout work/desktop-welcome-shell-fixes
git pull
sudo bash scripts/build-iso.sh
```

The script builds the Redro native package from the selected Git branch, stages it in a temporary local package repository, and builds the ISO into out/. It does not publish a GitHub Release. To choose another output folder, set REDRO_ISO_OUT.

A successful build proves that the image was assembled. It does not prove that the desktop, widgets, display, welcome flow, or hardware works on a particular computer.

## Required validation

- [ ] Boot in UEFI and legacy BIOS virtual machines.
- [ ] Confirm welcome screen appears once in the live session and can be reopened.
- [ ] Confirm the system-wide welcome autostart works for a newly created installed user.
- [ ] Confirm panel, menu, task list, tray, clock, and session actions.
- [ ] Confirm Nemo opens for folders and from Control Center.
- [ ] Confirm all three widgets launch, move, hide, and restore.
- [ ] Confirm preferred display mode is selected without forcing a fixed resolution.
- [ ] Test network, graphics, keyboard, pointer, audio, and shutdown.
- [ ] Implement and test a graphical installer before claiming installability.
