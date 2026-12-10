# Redro live ISO profile

This profile builds a bootable x86_64 live environment with the Redro GTK/WebKitGTK desktop host.

## Build status

The live ISO workflow builds the Redro Arch package, places it in a temporary local pacman repository, and runs Archiso with this profile. The workflow validates that exactly one non-empty ISO was produced, calculates a SHA-256 checksum, and uploads both as an artifact.

- Workflow: [Redro live ISO](https://github.com/mhamedshasho/Redro-OS/actions/workflows/live-iso.yml)
- Artifact name: `redro-live-x86_64-iso`
- Latest build results are available from the workflow run history.

## Scope and limitations

The image is an ephemeral live environment for evaluation. The live desktop is configured to run as an unprivileged `redro` user after a small boot-time account setup service. It is not yet an installer or a production release.

Current scope:
- Archiso BIOS and UEFI boot entries.
- Xorg + Openbox + GTK/WebKitGTK Redro shell.
- NetworkManager enabled in the live image.
- zram-generator configuration.
- Native bridge for system status and desktop application discovery/launching.
- The live session uses an automatically created, locked-password, unprivileged account; this is not a persistent installed-user setup.
- No graphical disk installer, signed Redro package repository, graphical updater, or desktop edition manager yet.

## Validation status

CI image creation is successful, but actual VM and physical-hardware boot tests remain pending. Follow [the VM test plan](../docs/VM_TEST_PLAN.md). Do not treat an uploaded artifact as proof of successful runtime validation.
