# Redro live ISO profile

This profile currently builds an experimental x86_64 live environment. It is not yet an installable operating-system release.

## Current live experience

- Archiso BIOS and UEFI boot entries.
- Xorg, Openbox, and the Redro GTK/WebKitGTK desktop host.
- A dedicated unprivileged `redro` live account, prepared before tty1 autologin.
- NetworkManager and zram configuration.
- Quiet kernel and systemd startup settings to reduce technical boot messages on the visible console.
- Boot-time account setup is explicitly enabled in the generated image and remains ordered before the login service.

The boot-message settings suppress routine status output from the visible boot console. They do not discard system logs; diagnostic information remains available in the journal.

## Installer status

There is currently no graphical disk installer in this image. The live desktop is for evaluation only. The graphical installer is a separate development milestone and must not be represented as available until it has been implemented and tested.

The planned installer flow is documented in [the installer design](../docs/INSTALLER_DESIGN.md). The first supported path should be UEFI with ext4 and a guided disk layout, with a clear disk identity, a review screen, and a final destructive-action confirmation. No disk may be modified before that confirmation.

## Build and validation

The GitHub Actions workflow:
1. Validates the live-session configuration.
2. Builds the Redro native desktop package.
3. Creates a temporary local package repository.
4. Enables the live account setup and NetworkManager services in the image.
5. Builds the ISO with Archiso.
6. Checks that exactly one non-empty ISO was produced.
7. Generates and uploads a SHA-256 checksum with the ISO artifact.

A successful CI build proves that the image was assembled and packaged. It does not prove that the image boots, that the graphical session works on real hardware, or that an installation succeeds.

## Required tests before release

- [ ] Boot the new image in a clean UEFI VM.
- [ ] Boot in legacy BIOS mode where supported.
- [ ] Confirm the live account setup completes before autologin.
- [ ] Confirm the Redro desktop opens without manual commands.
- [ ] Confirm boot output is clean while diagnostic logs remain available.
- [ ] Test network, graphics, keyboard, pointer, audio, and shutdown.
- [ ] Implement the graphical installer.
- [ ] Install to a disposable VM disk and boot the installed system with the ISO detached.
- [ ] Verify the installed user is unprivileged and the system remains usable after reboot.

Do not publish this evaluation image as a daily-use or installable release until the relevant runtime tests pass.
