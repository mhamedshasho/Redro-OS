# Redro live ISO profile

This profile builds a bootable x86_64 live environment with the Redro GTK/WebKitGTK desktop host.

The live image currently starts an ephemeral root session automatically and launches Redro under Openbox. It is intended for virtual-machine and hardware evaluation only. It is not an installer and must not be treated as a production operating system.

The ISO workflow builds the pinned Arch package, places it in a temporary local pacman repository, and then runs `mkarchiso` with this profile.

Current scope:
- BIOS and UEFI boot entries from Archiso.
- Xorg + Openbox + GTK/WebKitGTK Redro shell.
- NetworkManager service enabled in the live image.
- No disk installer, partitioning workflow, persistent user setup, or release signing yet.
