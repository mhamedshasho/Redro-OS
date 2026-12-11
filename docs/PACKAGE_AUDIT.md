# Redro OS package audit

Audit date: 2026-12-11  
Audited ref: `work/iso-testing-readiness`  
Audit scope: Archiso package manifest, pacman repositories, native package recipe, and related GitHub Actions workflows.  
Audit type: Static repository review plus inspection of the current CI run. This is not a full package-database resolution on a clean Arch host.

## Summary

The current testing ISO package manifest is internally aligned with the explicit package-presence checks in `.github/workflows/live-iso.yml`. The native `redro-os` package recipe declares the runtime libraries used by the Qt 6/GIO application and installs the staged zram-generator configuration.

No package manifest changes are recommended in this audit. Preserve the current testing image scope; Firefox, LibreOffice, GIMP, and VLC remain future-ISO additions and are intentionally absent from the current manifest.

## Files inspected

- `iso/profile/packages.x86_64`
- `iso/profile/pacman.conf`
- `iso/profile/profiledef.sh`
- `native/host/PKGBUILD`
- `native/host/CMakeLists.txt`
- `.github/workflows/arch-package.yml`
- `.github/workflows/live-iso.yml`
- `docs/ARCH_PACKAGE.md`
- `README.md`

## Findings

### 1. ISO package manifest

- The manifest includes the Arch base, Linux kernel/firmware, CPU microcode, Archiso tooling, XFCE session components, Nemo, Papirus icon theme, audio stack, NetworkManager components, hardware inspection utilities, fonts, and the Redro native desktop package.
- Required desktop packages explicitly checked by the ISO workflow are present.
- The current manifest does not include Firefox, LibreOffice, GIMP, or VLC. This matches the declared project plan for a later ISO; do not add them to this testing build without an explicit scope change.
- Wine, Winetricks, Bottles, and AI/LLM runtimes are also absent, consistent with the README's stated optional/planned status.

### 2. Pacman configuration

- The profile enables `core`, `extra`, and `multilib`.
- Signature policy is `Required DatabaseOptional`, with local package signature checking optional.
- The ISO workflow prepends an isolated local repository for the branch-built `redro-os` package before invoking Archiso.

### 3. Native package recipe

- Package: `redro-os`, version `0.1.0-6`, architecture `x86_64`.
- Runtime dependencies: `qt6-base`, `glib2`, and `zram-generator`.
- Build dependencies: `cmake`, `ninja`, `gcc`, and `pkgconf`.
- The CMake target links Qt 6 Widgets and GIO; the declared runtime dependencies match those libraries.
- The package installs the native executable, desktop entry, and zram-generator configuration.
- The package recipe builds the native Qt application. It does not build or install the Rust bridge-core as a running service; the project documentation already records that limitation.

### 4. CI observations

- The latest inspected testing ISO run is run **232**, commit `69dfb42fd84c035977af6a2fa987d221030c6da1`.
- Its package/profile validation, native package build, hardware-inventory smoke test, ISO build, BIOS/UEFI boot-catalog validation, checksum generation, and artifact upload steps completed successfully.
- The separate `vm-smoke` job subsequently **failed** in the BIOS boot step. The ISO download and SHA-256 verification succeeded, and QEMU produced a non-empty BIOS screenshot, but the OCR output did not match any of the expected strings (`Redro`, `XFCE`, `login`, or `terminal`). The workflow therefore exited before the UEFI boot step, which was skipped.
- The uploaded VM evidence artifact was created, but the logs show only three files were uploaded; the BIOS screenshot and OCR text were not present in the artifact. The immediate failure is the OCR assertion, not a demonstrated package-resolution or ISO-build failure. The actual desktop boot state remains unverified.
- Earlier run 228 ended in failure and run 231 was cancelled; run 232 is the newest inspected run.

## Recommendations

1. Keep the current testing manifest unchanged until the current VM smoke job finishes.
2. Before adding Firefox, LibreOffice, GIMP, and VLC, measure the resulting ISO size and build time, then add explicit package-presence checks for the later ISO profile.
3. Fix the BIOS VM smoke test before treating the ISO as VM-verified: preserve the screenshot and OCR output even on failure, inspect the captured screen and QEMU log, and avoid relying on a single fragile OCR text match as the only boot criterion. Then rerun BIOS and UEFI tests.
4. Run a clean Arch package resolution/build after any manifest or PKGBUILD change; static checks alone cannot prove every package remains available in the configured repositories.
5. Consider removing `rust` from the Arch package workflow's install list only if the workflow no longer needs it; the current PKGBUILD does not declare or invoke a Rust build. This is an efficiency suggestion, not a build blocker.
6. Keep the bridge-core packaging/integration as a separate task; do not imply that installing `redro-os` currently enables a bridge daemon.

## Audit conclusion

**Static audit: complete.** No blocking package-manifest defect was identified in the inspected files.  
**Runtime package resolution: not independently performed.**  
**ISO VM verification: failed/incomplete in run 232.**  
**Stable release approval: not granted or implied.**
