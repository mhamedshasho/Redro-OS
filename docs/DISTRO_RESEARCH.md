# Lessons from Established Linux Distributions

## Scope

This document records design patterns reviewed for Redro OS. It is not a claim that Redro has implemented or validated those projects' full feature sets. Redro remains an Arch-based x86_64 project, Arabic-first, lightweight, and AI-free for its first release.

## Projects reviewed

### Archinstall (Arch Linux)

Source: https://github.com/archlinux/archinstall

Patterns worth adopting:
- Guided steps with sensible defaults rather than requiring users to assemble every command.
- Separate general installation configuration from sensitive credentials.
- Allow configuration review and reuse without storing passwords in ordinary configuration.
- Keep an installation log that can be shared for diagnosis.
- Make language selection explicit and disclose translation completeness.

Redro adaptation:
- A graphical guided flow, not a terminal menu.
- Keep passwords out of exported diagnostic logs and reusable configuration.
- Provide a concise installation summary and downloadable diagnostic report.

### Calamares

Source: https://calamares.io/ and https://codeberg.org/Calamares/calamares\n\nUpstream maintenance has moved from the old GitHub repository to Codeberg; the old GitHub README explicitly directs users to the new forge. Redro should track the maintained Codeberg source and documentation, not treat the old GitHub mirror as the authoritative development location.

Patterns worth adopting:
- Use a distribution-independent installer framework rather than writing a partitioning engine from scratch.
- Compose the workflow from modules and distribution configuration.\n- Define the ordered view and execution phases in `settings.conf`; keep branding and module configuration in separate files.\n- Verify every selected module exists in the packaged build rather than copying an upstream example sequence blindly.
- Keep branding and distribution policy separate from the installer framework.
- Make destructive disk operations a clearly visible, deliberate stage.

Redro adaptation:
- Calamares remains the leading graphical installer candidate.
- Before packaging it, verify current availability, dependencies, module compatibility, bootloader support, and licensing for the target Arch repositories.
- Do not claim it is integrated until a reproducible ISO build and VM installation pass.

### Fedora Anaconda

Source: https://github.com/rhinstaller/anaconda

Patterns worth adopting:
- Separate storage, software, localization, user creation, and bootloader configuration.
- Present installation choices before applying them.
- Keep installer components and storage operations behind a privileged boundary.
- Provide structured logs and clear failure states.

Redro adaptation:
- Keep the Redro desktop UI separate from privileged installer operations.
- Require explicit final confirmation before partitioning or formatting.
- Show actionable errors instead of dumping technical console output to ordinary users.

## Redro design decisions

1. **Installer:** prefer a maintained graphical framework (Calamares is the current candidate) over a custom partitioning engine.
2. **Hardware scan:** inventory PCI, USB, block, graphics, network, audio, and storage devices using read-only system interfaces.
3. **Driver policy:** prefer in-kernel drivers and repository packages. Match by hardware IDs and package metadata; never run arbitrary vendor scripts.
4. **Offline behavior:** install only what is available locally; report devices needing network-provided firmware or drivers and provide a post-install route.
5. **Disk safety:** no automatic disk selection, no silent formatting, and no destructive action before a human-readable summary and final confirmation.
6. **Security:** installer privilege is isolated from the HTML desktop and its WebKit bridge.
7. **Diagnostics:** logs must omit passwords, encryption keys, and other secrets.
8. **Localization:** Arabic RTL is the default experience; English remains available.
9. **Size:** keep the live image to boot essentials, common firmware, network support, desktop, installer, and diagnostics. Add optional drivers to the installed target only when hardware detection and repository metadata justify them.
10. **No AI:** no AI packages, services, or assistant in the first release.

## Current implementation boundary

The read-only hardware inventory helper is being added as a foundation. It does not install drivers, partition disks, or replace a graphical installer. Calamares packaging and end-to-end installation remain gated on dependency verification and VM tests.

## Acceptance gates

- [ ] Verify Calamares package source, version, dependencies, and module availability for the selected Arch repositories.
- [ ] Build a branded minimal installer configuration.
- [ ] Verify Arabic RTL and English layouts.
- [ ] Verify UEFI installation on a disposable VM.
- [ ] Verify BIOS only if its bootloader path is explicitly supported and tested.
- [ ] Confirm cancellation before final approval leaves disks unchanged.
- [ ] Confirm the installed system boots after detaching the ISO.
- [ ] Verify hardware inventory on virtual and physical devices.
- [ ] Verify driver selection uses trusted repository packages only.
- [ ] Verify offline behavior and missing-firmware reporting.
- [ ] Verify logs contain no credentials.
- [ ] Measure ISO size and compare package-level changes.
