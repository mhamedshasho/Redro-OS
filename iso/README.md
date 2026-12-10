# Redro live ISO profile

This profile currently builds a live x86_64 evaluation image with the Redro GTK/WebKitGTK desktop host. The planned install ISO will be a separate first-install/recovery medium; routine updates will be delivered through signed packages and will not require downloading a new ISO.

## Latest CI build

- Status: successful package build, ISO image creation, file validation, checksum generation, and artifact upload.
- Workflow run: [GitHub Actions #48631750764](https://github.com/mhamedshasho/Redro-OS/actions/runs/48631750764)
- Commit: `71668eab1874848af9e4b06682813593835c923c`
- ISO filename: `redro-2026.12.10-x86_64.iso`
- Artifact: [redro-live-x86_64-iso](https://github.com/mhamedshasho/Redro-OS/actions/runs/48631750764/artifacts/16450336182)
- Artifact archive size: 1,219,282,779 bytes (about 1.22 GB).
- ISO SHA-256: `f9fb083868c587c412bc63f851bf729377d928b7626b0245e929cf6bd457eca5`
- Artifact archive SHA-256: `1f81915e0f1b9685a6693882892adbc520e8688e183c38ec6a1e885b91f74602`
- Artifact expiry: 2027-03-10.

The workflow builds the Redro Arch package, places it in a temporary local pacman repository, runs Archiso, checks that exactly one non-empty ISO file was produced, identifies it as a bootable ISO 9660 image, calculates its SHA-256 checksum, and uploads the ISO and checksum file. This CI validation does not prove that the ISO boots.

## Scope and limitations

The image is an ephemeral live environment for evaluation. The live desktop is configured to run as an unprivileged `redro` user after a boot-time account setup service. It is not yet an installer or a production release.

Current scope:
- Archiso BIOS and UEFI boot entries.
- Xorg + Openbox + GTK/WebKitGTK Redro shell.
- NetworkManager enabled in the live image.
- zram-generator configuration.
- Native bridge for system status and desktop application discovery/launching.
- The live session uses an automatically created, locked-password, unprivileged account; this is not a persistent installed-user setup.
- No graphical disk installer, signed Redro package repository, graphical updater, release-note feed/history, or desktop edition manager yet. The current ISO is not yet an installable release.

## Validation status

CI checks passed, including live-session configuration checks, package compilation, Archiso image creation, ISO file identification, checksum generation, and artifact upload. Actual VM and physical-hardware boot tests remain pending. Follow [the VM test plan](../docs/VM_TEST_PLAN.md). Do not treat an uploaded artifact as proof of successful runtime validation or 2 GB compatibility.
