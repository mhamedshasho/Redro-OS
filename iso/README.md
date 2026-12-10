# Redro live ISO profile

This profile currently builds a live x86_64 evaluation image with the Redro GTK/WebKitGTK desktop host. The planned install ISO will be a separate first-install/recovery medium; routine updates will be delivered through signed packages and will not require downloading a new ISO.

## Latest CI build

- Status: successful package build, ISO image creation, file validation, checksum generation, and artifact upload.
- Workflow run: [#44](https://github.com/mhamedshasho/Redro-OS/actions/runs/48595209657)
- Commit: `9c7393011d2f73651ff758c749e1200cefb9b034`
- ISO filename: `redro-2026.12.10-x86_64.iso`
- Artifact: [redro-live-x86_64-iso](https://github.com/mhamedshasho/Redro-OS/actions/runs/48595209657/artifacts/16428372167)
- Artifact size: 1,142,756,434 bytes (about 1.14 GB).
- ISO SHA-256: `10a5c84356484ea3455b0ea84ad482f8e503e05487bdc3459806c031c02cab8c`
- Artifact archive SHA-256: `8f13d21bf2fba2e2c1ee04810eb4ab051933b735edd052798fa6bce72fb7632a`
- Artifact expiry: 2027-03-10.

The workflow builds the Redro Arch package, places it in a temporary local pacman repository, runs Archiso, checks that exactly one non-empty ISO file was produced, calculates its SHA-256 checksum, and uploads the ISO and checksum file. This CI validation does not prove that the ISO boots.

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
