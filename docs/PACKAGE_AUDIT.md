# Redro OS package audit

Audit date: 2026-12-11  
Audited ref: `work/iso-testing-readiness`  
Audit branch: `agent-2/package-audit`  
Audit scope: Archiso package manifest, pacman repositories, native package recipe, and related GitHub Actions workflows.  
Audit type: Static repository review plus inspection of the recorded CI evidence. No clean Arch package-database resolution was run during this audit.

## Summary

The current testing ISO package manifest is internally aligned with the explicit package-presence checks in `.github/workflows/live-iso.yml`. The native `redro-os` package recipe declares the runtime libraries used by the Qt 6/GIO application and installs the staged zram-generator configuration.

A CI correctness issue was found and fixed on this audit branch: the standalone Arch package workflow previously invoked the PKGBUILD without setting `REDRO_BUILD_REF`. Since the PKGBUILD defaults that variable to `main`, package CI triggered by a feature-branch push or pull request could build the default-branch source instead of the code under test. The workflow now passes the PR head branch (or current ref for push/manual runs) into makepkg.

No ISO package manifest changes are recommended. Firefox, LibreOffice, GIMP, and VLC remain future-ISO additions and are intentionally absent from the current testing manifest.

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

## Files changed

- `.github/workflows/arch-package.yml`
- `docs/PACKAGE_AUDIT.md`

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
- The package recipe does not build or install the Rust bridge-core as a running service; the project documentation already records that limitation.

### 4. Package workflow defect fixed on audit branch

- Before this change, `.github/workflows/arch-package.yml` ran `makepkg` without `REDRO_BUILD_REF`.
- `native/host/PKGBUILD` defaults `REDRO_BUILD_REF` to `main`, so branch-triggered package CI could fetch and build main rather than the PR/push source.
- The workflow now sets `REDRO_BUILD_REF` to `github.head_ref || github.ref_name` and explicitly forwards it through `su` to `makepkg`.
- The workflow no longer installs `rust` for this package job. The current PKGBUILD and CMake target do not invoke Cargo or compile the bridge-core; Rust remains appropriate in the dedicated bridge workflow.
- This change is committed but has not yet been validated by a new GitHub Actions run.

### 5. Existing ISO CI evidence

- The previously recorded testing ISO run is run **232**, commit `69dfb42fd84c035977af6a2fa987d221030c6da1`.
- Its package/profile validation, native package build, hardware-inventory smoke test, ISO build, BIOS/UEFI boot-catalog validation, checksum generation, and artifact upload steps completed successfully.
- The separate `vm-smoke` job failed in the BIOS boot step. ISO download and SHA-256 verification succeeded, and QEMU produced a non-empty BIOS screenshot, but OCR did not match the expected strings (`Redro`, `XFCE`, `login`, or `terminal`). UEFI was skipped after that failure.
- The recorded VM evidence artifact did not contain the BIOS screenshot or OCR text. The failure establishes that the automated boot assertion failed; it does not by itself establish whether the desktop failed to boot.
- Run 232 is historical evidence from before the workflow change above. A fresh run is required to validate the modified workflow.

## Recommendations

1. Keep the current testing manifest unchanged; do not add the four planned desktop applications until the later ISO scope is approved.
2. Trigger the Arch package workflow from this branch and from a pull request to confirm it builds the checked-out branch source.
3. Run clean Arch package resolution/build after manifest or PKGBUILD changes; static inspection cannot prove repository availability.
4. Repair the BIOS VM evidence path so screenshots, OCR output, and QEMU logs are retained even when assertions fail. Then validate both BIOS and UEFI boots.
5. Keep bridge-core packaging/integration separate; installing `redro-os` does not currently enable a bridge daemon.

## Audit conclusion

**Static package audit: complete.** No blocking package-manifest defect was identified.  
**Package workflow source-ref defect: fixed on `agent-2/package-audit`; CI confirmation pending.**  
**Runtime package resolution: not independently performed.**  
**ISO VM verification: failed/incomplete in recorded run 232.**  
**Stable release approval: not granted or implied.**
