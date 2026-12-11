# Linux Package Source Support

## Goal

Redro should let users discover and update applications from the major Linux distribution and application ecosystems without pretending that every ecosystem is interchangeable or equally trusted.

Redro is Arch Linux based. Its native system package manager remains pacman/libalpm. Other application formats are optional integrations and must keep their own package manager, signature model, permissions, and update process.

## Support matrix

| Source or format | Redro policy | Update mechanism | Trust and limitations |
|---|---|---|---|
| Official Arch repositories | Required, native | pacman/libalpm | Signed repository databases and packages; this is the authoritative OS update path. |
| Redro binary repository | Required before stable release; not configured yet | pacman/libalpm | Must use signed repository metadata and signed packages. Never mark this complete until hosting, key management, rotation, and client configuration are tested. |
| AUR | Optional | Existing paru/yay only | Community PKGBUILDs are build recipes, not official signed binary packages. Show source, maintainer, build review warning, and explicit approval. Never run AUR builds as root. |
| Flatpak / Flathub | Supported optionally | flatpak | User-approved remote setup; verify remote configuration and application permissions. Flathub must not be silently enabled during installation. |
| Snap | Optional, not bundled by default | snap | Requires snapd and its service. Detect only when installed and configured; do not silently install or enable the daemon. |
| AppImage | Supported as a portable format | Publisher-specific updater, when available | There is no universal AppImage repository or update command. Verify publisher update metadata/signatures where offered; otherwise explain that the user must obtain updates from the publisher. |
| Nix packages | Future integration candidate | nix profile / Nix tooling | Requires a separately designed Nix installation and profile model. Do not mix Nix store management with pacman transactions. |
| Distrobox / containerized distro packages | Future integration candidate | The container's native package manager | Packages belong to the container, not the host OS. Show container identity and never present container updates as host security updates. |
| Debian/APT, Fedora/RPM, openSUSE/Zypper repositories | Not native host sources | Not applicable on the Arch host | These package databases and dependency systems cannot be safely merged into the host pacman transaction. Applications from these ecosystems may be used through suitable containers, not installed directly into the Redro host. |
| Steam and game launchers | Optional application integrations | Their own clients | Game/runtime updates are not OS updates and must be displayed separately. |

## Unified Update Center requirements

The Update Center may present one overview, but it must retain a separate result and transaction for every source.

For each source show:
- Installed / not installed / configured / not configured.
- Last checked time and check result.
- Available update count and download size when the source provides them.
- Security status only when the source exposes trustworthy security metadata.
- Exact source name and whether it is official, community-maintained, or publisher-managed.
- A source-specific changelog when available.
- A separate explicit action to review and apply updates.

Never:
- Claim that Redro is fully up to date when one or more sources failed, were skipped, or were not checked.
- Treat an unavailable source as having zero updates.
- Run multiple package managers concurrently when they may conflict over files or services.
- pass arbitrary shell commands, package names, flags, or executable paths from UI input to a privileged process.
- install or enable Snap, Flathub, AUR helpers, Nix, or containers without explicit user approval.
- report application-format updates as a substitute for kernel, firmware, or OS security updates.

## Transaction safety

1. Check that the source's native service and metadata are available.
2. Acquire a per-source operation lock and prevent conflicting host package transactions.
3. Display the exact source, package list, version changes, removals, download size, and required disk space when known.
4. Require user approval before any installation, removal, remote addition, or source enablement.
5. Delegate signature and dependency verification to the source's native package manager.
6. Stream progress and preserve the native package-manager exit status.
7. Report success only after the manager confirms completion.
8. On failure, show the source-specific error and retain logs needed for diagnosis; never claim that a partial transaction succeeded.
9. Keep source checks independent so a failure in one ecosystem does not hide results from another.

## Security and release gates

Before stable release:
- Configure the official signed Arch repositories and validate their keyrings.
- Build and host the Redro binary repository with reproducible package publication, signed metadata, key rotation/revocation documentation, and tested client trust.
- Verify that the updater never accepts untrusted repository overrides from UI-originated input.
- Test interrupted downloads, active pacman locks, insufficient disk space, unreachable mirrors, invalid signatures, and power interruption in disposable virtual machines.
- Confirm that optional ecosystems remain opt-in and that their status is clearly separated from host OS security status.
- Publish a source-by-source support table in the user guide and release notes.

## Current implementation boundary

The native Control Center has an update dashboard with source-specific checks for Arch, configured Flatpak remotes, optional configured Snap, existing AUR helpers, AppImage publisher-managed updates, and the Redro release channel. The current Arch update action delegates to pacman and its own signature/dependency checks.

This dashboard is not yet a complete secure universal updater. A dedicated signed Redro repository, a narrow privileged transaction service, unified progress/error recovery, complete disk-space preflight, and runtime validation remain release blockers. Do not describe the updater as fully secure or all-source transactional until those gates pass.
