# Redro OS — Project Status

## Implemented foundations
- Responsive Arabic/English desktop prototype with local appearance settings and window management.
- Desktop first-run language now defaults to Arabic with RTL document direction; an explicit saved English or Arabic preference is respected.
- First-release desktop scope explicitly excludes AI; launcher, translations, app metadata, and preview documentation no longer include an AI assistant.
- GTK4/WebKitGTK native host direction and Rust request validator.
- Validated bridge methods for system status, application listing, and desktop-ID-based application launching.
- Request size limits, method/parameter validation, rate limiting, and duplicate request rejection.
- Archiso live profile and CI workflow for an x86_64 evaluation image.
- Read-only `redro-hardware-scan` helper for PCI graphics/network/audio, USB devices, block storage, network interfaces, and kernel details.
- Lightweight `pciutils`, `usbutils`, and `iproute2` inventory dependencies included in the live profile.
- CI smoke test executes the read-only scanner and checks that all inventory sections are emitted.
- Distro installer research covering Archinstall, Calamares, and Fedora Anaconda, with Redro-specific security and UX decisions in `docs/DISTRO_RESEARCH.md`.
- Quiet boot parameters for BIOS and UEFI, plus explicit live-user setup service enablement in the generated image.
- ZRAM configuration included; performance still requires measurement.

## Fixes and safeguards
- Native bridge requests are validated before dispatch; arbitrary shell commands and executable paths are not accepted.
- Applications are launched by validated desktop-entry ID.
- Native host navigation is restricted to canonical local shell resources.
- The live session is designed around an unprivileged ephemeral account.
- CI checks package construction, ISO creation, ISO format, BIOS/UEFI El Torito entries, checksum generation, and artifact upload (Build #77); these checks do not replace VM boot testing.
- Added a manually triggered QEMU workflow for BIOS and UEFI boot attempts, requiring Redro desktop text in screenshot OCR and saving screenshots, OCR output, QEMU logs, and ISO checksum evidence; it has not yet been executed.

These are implementation facts, not proof that the complete OS has passed runtime testing.

## Known problems and required fixes

| Problem | Required fix / verification |
|---|---|
| Build #77 passed CI checks for ISO creation, ISO 9660 format, and BIOS/UEFI boot-catalog entries; runtime boot is still unverified. | Boot the exact Build #77 ISO in UEFI and legacy BIOS VMs where feasible; verify automatic unprivileged login and retain journal diagnostics. |
| No graphical installer exists yet; the current ISO remains live-only. | Verify Calamares packaging and modules for Arch, integrate a branded configuration, then test full installation and first boot in disposable VMs. |
| Hardware inventory exists but is not connected to driver installation. | Validate the read-only scanner on real devices, then match hardware IDs against trusted repository package metadata. |
| No graphical package updater exists yet. | Implement signed metadata, visible changelogs, transaction previews, and a narrowly scoped privileged service. |
| Hardware support is not established. | Test graphics, Wi-Fi, audio, storage, and session behavior on representative devices. |
| 2 GB RAM operation is unverified. | Measure idle and workload memory; do not advertise compatibility until supported by results. |
| Desktop switching is not implemented. | Design safe package-group transitions, including LXQt. |

## Release and ISO policy
Routine updates should use signed package repositories. A new ISO is reserved for initial installation, recovery, and major milestones where a consolidated image is useful. Every successful ISO build from the main branch is automatically published as a GitHub pre-release with its ISO, SHA-256 checksum, build number, commit, and testing warning. Pull-request builds remain temporary CI artifacts and are not published. A stable release still requires explicit validation and a deliberate release decision.

## Future direction
1. Pass VM boot and runtime validation.
2. Build a dedicated graphical installer.
3. Implement secure in-place updates with changelogs and update history.
4. Add optional desktop editions without reinstalling.
5. Test low-memory and modern hardware and publish measured results.
6. Publish major milestone ISOs through GitHub Releases.

## Costs
The project currently relies on GitHub repository hosting, GitHub Pages, Actions, and Releases. Availability, quotas, artifact retention, and storage limits depend on GitHub's current plan and policies. Practical costs include developer time, electricity, internet access, and test hardware. No paid subscription or user fee is currently announced. Costs must be reviewed if build volume, storage, signing infrastructure, or external services expand.

## Team
- **Mhamed Shasho** — project creator.
- **Safaa Alkadoar (صفاء القدور)** — mother; acknowledged with love and gratitude.
- **Husain Sha Sho (حسين شاشو)** — father; acknowledged with love and gratitude.

**Redro** is the project/team identity. The family acknowledgements do not imply technical roles or endorsements beyond what is stated here.
