# Redro OS Installer

## Current implementation

The live image includes an **Install Redro OS** desktop shortcut and application-menu entry. It launches Archinstall's interactive text installer inside KDE Plasma Terminal. This is not a graphical Calamares installer.

After Archinstall returns successfully, the Redro wrapper checks for a completed target mounted at `/mnt`. If found, it:
1. Copies the bundled Redro package into the target.
2. Installs the package with the target's pacman.
3. Enables NetworkManager and SDDM.
4. Applies Redro user defaults from `/etc/skel` to existing user home directories.
5. Applies the Redro GRUB theme and regenerates GRUB configuration when a GRUB installation is present.

The Redro package includes the Qt Control Center, GTK themes, wallpaper, Conky widget configurations, widget-position helper, display helper, and KDE Plasma defaults.

## Limitations

- This is a guided TUI installer path, not the requested graphical installation experience.
- The post-install step depends on Archinstall leaving the target mounted at `/mnt`; that assumption must be verified against the exact Archinstall version in the ISO.
- The wrapper does not yet provide its own partition editor, encryption workflow, dual-boot assistant, rollback, or recovery UI.
- The installer and post-install path have not yet passed a complete disposable-disk end-to-end test or a physical-machine installation.
- Do not advertise installation as production-ready until the acceptance tests below pass.

## Acceptance tests

- [ ] Installer shortcut is visible on the live desktop and in the application menu.
- [ ] Archinstall starts without manual terminal commands.
- [ ] User can cancel without starting post-install operations.
- [ ] Target disk and destructive partition choices are clearly shown by Archinstall.
- [ ] Installation completes on a disposable test target.
- [ ] The target remains mounted at `/mnt`, or the wrapper safely discovers and mounts it.
- [ ] Redro package installs successfully into the target and resolves its dependencies.
- [ ] NetworkManager and SDDM are enabled in the target.
- [ ] GRUB theme is applied and `grub-mkconfig` succeeds when GRUB is selected.
- [ ] User home receives Redro defaults without overwriting existing user files.
- [ ] First installed login shows Redro Welcome exactly once.
- [ ] Installed system boots after removing the ISO.
- [ ] Dolphin is the default file manager; Redro themes, wallpaper, panel, and widgets load.
- [ ] Repeat on a physical test machine with a verified backup and a separate test target.

## Future graphical installer

Calamares remains a candidate for a future graphical installer, subject to current Arch package availability, module compatibility, branding, bootloader support, and destructive-operation safeguards. Do not claim Calamares is included until the package and full installation workflow are actually integrated and tested.
