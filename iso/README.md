# Redro live ISO profile

This profile builds an experimental x86_64 live environment for evaluation. It is not an installable operating-system release.

## Current live experience

- Archiso BIOS and UEFI boot entries.
- Xorg with an XFCE desktop session.
- A native Qt 6 Redro Control Center application; the HTML/CSS/JavaScript website is a documentation and design preview, not the live desktop.
- A dedicated unprivileged `redro` live account, prepared before tty1 autologin.
- Nemo as the default directory handler and Papirus-Dark as the staged icon theme.
- NetworkManager and zram configuration.
- Quiet kernel and systemd startup settings to reduce technical boot messages on the visible console.

The boot-message settings suppress routine status output from the visible boot console. They do not discard system logs; diagnostic information remains available in the journal.

## Installer status

There is currently no graphical disk installer in this image. The live desktop is for evaluation only. The graphical installer is a separate development milestone and must not be represented as available until it has been implemented and tested.

The planned installer flow is documented in [the installer design](../docs/INSTALLER_DESIGN.md). The first supported path should be UEFI with ext4 and a guided disk layout, with a clear disk identity, a review screen, and a final destructive-action confirmation. No disk may be modified before that confirmation.

## Build and validation

The GitHub Actions workflow:

1. Validates the XFCE live-session configuration and required package list.
2. Builds the Redro native desktop package from the selected branch.
3. Creates a temporary local package repository for the disposable build.
4. Enables the live account setup and NetworkManager services in the image.
5. Builds the ISO with Archiso.
6. Checks that exactly one non-empty ISO was produced and that its El Torito catalog contains BIOS and UEFI boot entries.
7. Generates and uploads a SHA-256 checksum with the testing ISO artifact.
8. Downloads the artifact again, verifies its checksum, and attempts separate legacy BIOS and UEFI QEMU boots.
9. Uploads VM screenshots, OCR output, and QEMU logs as diagnostic evidence, including when a boot check fails.

The CI VM smoke test is an automated visual boot check, not a complete interactive desktop test. A successful ISO build or bootloader catalog check does not prove that the graphical session, applications, devices, or shutdown behavior work correctly. Review the VM evidence and complete the manual checks in [the VM test plan](../docs/VM_TEST_PLAN.md).

The temporary package repository is unsigned and exists only inside the disposable CI build job. It is not a production package repository and must not be copied into installed systems.

## Required tests before release

- [ ] Boot the new image in a clean UEFI VM.
- [ ] Boot in legacy BIOS mode where supported.
- [ ] Confirm the live account setup completes before autologin.
- [ ] Confirm XFCE starts without manual commands.
- [ ] Confirm Nemo and Papirus-Dark behave as expected.
- [ ] Launch Redro Control Center and inspect its main pages.
- [ ] Test network, graphics, keyboard, pointer, audio, reboot, and shutdown.
- [ ] Implement the graphical installer.
- [ ] Install to a disposable VM disk and boot the installed system with the ISO detached.
- [ ] Verify the installed user is unprivileged and the system remains usable after reboot.

Do not publish this evaluation image as a daily-use or installable release until the relevant runtime tests pass.
