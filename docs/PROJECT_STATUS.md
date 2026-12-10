# Redro OS — Project Status

## Current development phase

**ISO builds and ISO releases are paused.** The project is now focused on completing and validating the native frontend and backend before producing another image. The ISO workflow is intentionally disabled; do not enable it as part of routine frontend/backend work.

## Implemented foundations

- Arch Linux base and Archiso live profile are present in the repository, but image generation is on hold.
- Native XFCE X11 packages and session startup are configured as the current live desktop fallback.
- NetworkManager, hardware inventory tools, Mesa, firmware, CPU microcode, and ZRAM are included in the live profile.
- Repository-root Redro artwork is staged for later image integration: logo and icon contact sheet.
- Read-only `redro-hardware-scan` inventories PCI graphics/network/audio, USB devices, block storage, network interfaces, and kernel details.
- Rust bridge core validates protocol v1 requests, request identifiers, exact method parameters, desktop-entry identifiers, and message size.
- Native host code can report basic system status, enumerate visible desktop applications, and launch an application through its desktop-entry identifier.
- The host and bridge have CI build/test workflows, but compilation is not runtime verification.

## Frontend decision

- Production Redro desktop UI must be native GTK4/Linux UI.
- The HTML/CSS/JavaScript desktop is a visual prototype only; it is not the OS and must not be presented as the production desktop.
- The current GTK/WebKit host is an integration experiment, not the final frontend architecture.
- The existing XFCE session remains the usable desktop baseline until the native Redro frontend is ready.
- The GitHub Pages website remains a documentation/download portal only.

## Backend decision

- Keep the Rust bridge core small and strictly validated.
- Keep normal user-session operations separate from privileged administration.
- Do not add arbitrary shell execution, arbitrary file access, package-manager commands, or root access to the UI bridge.
- Package updates, installer operations, power controls, and account management need independent authorization designs and explicit user confirmation.
- No AI components are part of the initial OS.

## Known gaps

| Area | Current state | Required work |
|---|---|---|
| Native frontend | Not complete | Build the GTK4 Redro shell, navigation, launcher, settings surfaces, and accessible states. |
| Backend API | Minimal foundation | Define stable response schemas, complete validation/error handling, and add tests for each supported method. |
| App catalog | Basic discovery and launch | Add deterministic sorting, categories, icon resolution, empty/error states, and launch feedback. |
| System status | Basic host/kernel/memory/CPU/disk snapshot | Add safe, clearly defined status fields and test unavailable metrics. |
| Settings | Not implemented | Design native settings modules and connect only approved unprivileged operations. |
| Package updater | Not implemented | Design signed metadata, transaction previews, changelogs, and a narrowly scoped privileged service. |
| Installer | Not implemented | Complete installer research, authorization design, and disposable-VM tests later. |
| Hardware validation | Scanner only | Test representative graphics, Wi-Fi, audio, storage, and power behavior. |

## Completion gate before ISO resumes

1. Native GTK4 frontend is implemented and builds successfully.
2. Backend API contracts are documented and covered by automated tests.
3. Frontend-to-backend integration works without WebKit or a browser runtime.
4. App discovery and launch are verified in a real Linux session.
5. Error handling, accessibility, keyboard navigation, and RTL behavior are reviewed.
6. No unsafe privileged operation is exposed through the unprivileged bridge.
7. Project owner explicitly approves resuming ISO builds.

## Costs

The project currently relies on GitHub repository hosting, GitHub Pages, Actions, and Releases. Availability, quotas, artifact retention, and storage limits depend on GitHub's current plan and policies. Practical costs include developer time, electricity, internet access, and test hardware. No paid subscription or user fee is currently announced.

## Team

- **Mhamed Shasho** — project creator.
- **Safaa Alkadoar (صفاء القدور)** — mother; acknowledged with love and gratitude.
- **Husain Sha Sho (حسين شاشو)** — father; acknowledged with love and gratitude.

**Redro** is the project/team identity. The family acknowledgements do not imply technical roles or endorsements beyond what is stated here.
