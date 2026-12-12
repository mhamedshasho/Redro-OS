# Redro OS Installer

## Current implementation

The live image includes an **Install Redro OS** desktop shortcut and application-menu entry. It opens a Redro graphical wizard inside KDE Plasma Terminal. The wizard collects the full name, username, password, country/locale, keyboard layout, target disk, and installation mode; it detects NTFS/Windows partitions before any disk operation and requires a final review.

Erase mode generates an Archinstall configuration for the selected disk and runs the real Archinstall engine non-interactively after the graphical confirmation. Windows-preserving and manual modes carry the collected settings into Archinstall and leave partition selection to its review interface rather than guessing free-space geometry. This is a Redro graphical front-end, not a claim that Calamares is included.

After Archinstall returns successfully, the Redro wrapper checks for a completed target mounted at `/mnt`. If found, it:
1. Copies the bundled Redro package into the target.
2. Installs the package with the target's pacman.
3. Enables NetworkManager and SDDM.
4. Applies Redro user defaults from `/etc/skel` to existing user home directories.
5. Applies the Redro GRUB theme and regenerates GRUB configuration when a GRUB installation is present.

The Redro package includes the Qt Control Center, GTK themes, wallpaper, Conky widget configurations, widget-position helper, display helper, and KDE Plasma defaults.

## Limitations

- The partition engine is Archinstall. Windows-preserving and manual modes still show Archinstall's partition review after the Redro wizard; Redro does not yet implement its own NTFS shrinker or partition editor.
- The post-install step depends on Archinstall leaving the target mounted at `/mnt`; that assumption must be verified against the exact Archinstall version in the ISO.
- The wrapper does not yet provide its own NTFS shrinker, encryption workflow, rollback, or recovery UI.
- The installer and post-install path have not yet passed a complete disposable-disk end-to-end test or a physical-machine installation.
- Do not advertise installation as production-ready until the acceptance tests below pass.

## Acceptance tests

- [ ] Installer shortcut is visible on the live desktop and in the application menu.
- [ ] Graphical wizard starts without manual terminal commands.
- [ ] Windows detection is correct on UEFI/GPT and legacy/MBR test disks.
- [ ] Erase mode configuration is accepted by the exact Archinstall version in the ISO.
- [ ] Alongside/manual mode preserves the Windows EFI and NTFS partitions through the Archinstall review.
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

## Future partition engine

A native Redro partition editor or a tested Calamares integration can replace the Archinstall partition review later, subject to package availability, module compatibility, branding, bootloader support, and destructive-operation safeguards. Do not claim that replacement is included until the package and full installation workflow are integrated and tested.
