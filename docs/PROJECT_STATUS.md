> **Release note (2026-12-11):** GitHub Releases contains a non-prerelease `v2026.1` with an x86_64 ISO and SHA-256 sidecar. This confirms that an ISO artifact was published; it does **not** by itself prove successful boot, installation, hardware compatibility, or production readiness. Keep the completion gate below in force until those checks are documented.

# Redro OS — Project Status

## Current development phase

**Production ISO publishing remains paused.** The opt-in testing workflow on `work/iso-testing-readiness` has successfully built test images in earlier runs, but the latest desktop-fix build is being validated. It uploads Actions artifacts only and does not publish a GitHub Release. The VM smoke tests have not yet demonstrated a successful BIOS/UEFI desktop boot.

## Implemented foundations

- Arch Linux base and Archiso live profile are present. The opt-in testing workflow is staged on the development branch; no new ISO artifact has been built from it yet.
- XFCE is the live desktop session. The live image uses a dedicated unprivileged `redro` account and tty1 autologin followed by `startx`; SDDM is not the active live-session login path.
- Initial XFCE defaults are staged in the skeleton user's xfconf channels: Adwaita dark appearance, Papirus-Dark icon theme, font rendering and cursor defaults, four workspaces, compositor settings, desktop icon visibility, and session logout behavior.
- The testing profile sets Nemo as the default directory handler through XDG MIME associations and XFCE helper preferences; the Control Center File Manager setting also launches Nemo. Thunar remains available as an XFCE dependency/tool.
- Three independent Conky widgets are configured for the XFCE live-session user: clock/date, calendar, and CPU/memory/root-disk monitor. Their appearance has been refreshed. Control Center toggles now save autostart state and immediately start/stop the selected widget; live XFCE behavior remains to be verified.
- A Redro XFCE panel profile is seeded with an applications menu, task list, system tray, audio control, clock, and session actions. It still needs runtime validation.
- A display initializer uses XRandR preferred modes for connected outputs instead of forcing a fixed resolution; multi-monitor and scaling tests remain open.
- A first-run Redro welcome dialog is implemented in the native Control Center.
- The Control Center now provides an interim System Updates page that launches `pkexec pacman -Syu` in a terminal and relies on pacman/PolicyKit for transaction review and approval. It updates configured Arch repository packages, not the ISO. The dedicated graphical updater and signed Redro repository are still not implemented.
- NetworkManager, hardware inventory tools, Mesa, firmware, CPU microcode, and ZRAM are included in the live profile.
- Repository-root Redro artwork is staged for later image integration: logo and icon contact sheet.
- Read-only `redro-hardware-scan` inventories PCI graphics/network/audio, USB devices, block storage, network interfaces, and kernel details.
- Rust bridge core validates protocol v1 requests, request identifiers, exact method parameters, desktop-entry identifiers, and message size.
- Native Qt 6 host code provides an initial control-center interface and uses GLib/GIO to enumerate and launch visible desktop applications through desktop-entry identifiers. The catalog is alphabetically sorted and shows an explicit empty-search state; catalog memory is released when the window closes.
- The overview reads processor model, memory usage, system uptime, kernel, desktop session, root filesystem free space, battery availability, NetworkManager connectivity, and audio output status using read-only system interfaces and optional command-line status tools.
- Overview quick actions open the native network connection editor and audio mixer when installed; the settings page also exposes those native tools.
- Arabic locale detection applies right-to-left layout direction. Full Arabic translation and complete small-screen visual validation remain open.
- The Rust bridge validator has expanded edge-case coverage. The v1 request contract, method parameters, and C ABI validation codes are documented in `docs/BRIDGE_API.md`.
- The host and bridge have CI build/test workflows, but compilation is not runtime verification.
- The ISO testing branch adds an opt-in Archiso build that compiles the native `redro-os` package from the selected branch, stages it in a temporary unsigned CI-only local repository, and uploads an ISO plus SHA-256 artifact without publishing a release. This is a test pipeline, not the production signed repository.
- `docs/BRIDGE_API.md`, `docs/FIXES.md`, and `docs/KNOWN_PROBLEMS.md` track the current contract and verified development status.

## Frontend decision

- XFCE is the selected desktop environment; Redro-specific control-center UI is a separate native Qt 6 application.
- The HTML/CSS/JavaScript desktop is a visual prototype only; it is not the OS and must not be presented as the production desktop.
- The earlier GTK4 host has been superseded by the XFCE/Qt 6 architecture. No WebKit or browser runtime is part of the production desktop.
- XFCE is the real desktop environment and remains the usable desktop baseline while Redro's optional Qt control center is developed.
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
| Native frontend | Qt 6 control-center foundation is packaged by the testing ISO workflow | Verify it launches and its Overview, Applications, widgets, and settings surfaces work in a live XFCE session. |
| Backend API | Request protocol v1 and validator error codes documented; expanded Rust edge-case tests | Freeze response schemas, implement a running service/transport, and define timeout/reconnect behavior. |
| App catalog | Basic discovery and launch | Add deterministic sorting, categories, icon resolution, empty/error states, and launch feedback. |
| System status | Read-only CPU, memory, uptime, kernel, session, storage, battery, network, and audio summaries | Add automated parser tests and runtime verification on supported hardware and audio/network stacks. |
| Desktop widgets | Three styled Conky widgets; immediate reversible show/hide controls | Verify dragging, window controls, scaling, calendar availability, startup, and resource use in a real XFCE session. |
| Settings | XFCE defaults, Redro Dark/Light themes, compositor/shadow controls, display initializer, native settings launchers, Nemo file manager | Verify theme availability, panel profile, display scaling, persistence, Arabic translation, responsive behavior, and runtime behavior in a real XFCE session. |
| Package updater | Interim terminal action runs `pkexec pacman -Syu` against configured Arch repositories | Build signed Redro repository, graphical updater, update metadata/changelogs, and a narrowly scoped privileged service. |
| Installer | Not implemented | Complete installer research, authorization design, and disposable-VM tests later. |
| Hardware validation | Read-only scanner and VM/hardware test plans | Run the opt-in ISO workflow, boot in UEFI and BIOS VMs, then test representative graphics, Wi-Fi, audio, storage, and power behavior. |
| Windows compatibility | multilib repository section is present in the Archiso pacman configuration; Wine tools are not in the ISO package list | Design and test an optional Wine/Bottles/Winetricks package set, per-app prefixes, graphics paths, and application-specific compatibility reports. |

## Production release gate (testing builds are allowed)

1. Native Qt 6 control center builds and launches in an XFCE session.
2. Backend API contracts are documented and covered by automated tests.
3. Frontend-to-backend integration works without WebKit or a browser runtime.
4. App discovery and launch are verified in a real Linux session.
5. Error handling, accessibility, keyboard navigation, and RTL behavior are reviewed.
6. No unsafe privileged operation is exposed through the unprivileged bridge.
7. Project owner reviews the test results and explicitly approves any production ISO publication.

## Costs

The project currently relies on GitHub repository hosting, GitHub Pages, Actions, and Releases. Availability, quotas, artifact retention, and storage limits depend on GitHub's current plan and policies. Practical costs include developer time, electricity, internet access, and test hardware. No paid subscription or user fee is currently announced.

## Team

- **Mhamed Shasho** — project creator.
- **Safaa Alkadoar (صفاء القدور)** — mother; acknowledged with love and gratitude.
- **Husain Sha Sho (حسين شاشو)** — father; acknowledged with love and gratitude.

**Redro** is the project/team identity. The family acknowledgements do not imply technical roles or endorsements beyond what is stated here.
