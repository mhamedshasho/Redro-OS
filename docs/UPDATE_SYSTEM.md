# Redro OS Update System

## Product rule
**Install once. Update the installed system in place.**

The ISO is an installation and recovery medium. It is not the routine update mechanism. An installed Redro system receives normal updates through signed package repositories without repeatedly downloading the ISO.

## User-visible update notes and history

Every published Redro update must include release metadata and a human-readable changelog. The graphical updater must show the changelog directly underneath the update's version/title, before the user approves installation.

Each update entry should include:
- Version and publication date.
- Update type: security, system, desktop appearance, Redro applications, drivers/firmware (only when actually shipped), or desktop edition.
- A short summary.
- A bullet list titled **What's included in this update** describing concrete user-visible and technical changes.
- Download size and required free disk space when known.
- Whether a restart or logout is required, and why.
- Any important compatibility note or action required from the user.

The updater should provide:
- An available-updates view with one expandable entry per update; show its changelog underneath by default when selected.
- A **What's new** history view for already installed updates.
- A clear distinction between the release notes and the package list: release notes explain the changes, while the transaction summary lists the exact packages that will be installed, upgraded, or removed.
- A link to the full release notes for users who want more detail.

Release metadata must be published alongside signed repository packages, not fetched from an arbitrary third-party endpoint. Do not invent changelog entries: every published note must be tied to the actual changes in that release. Theme and appearance updates should be delivered as versioned Redro packages, so users can update them without downloading a new ISO.

## Update classes

### Routine updates
- Refresh repository metadata.
- Resolve available package updates.
- Download only the required package archives.
- Verify repository signatures and package integrity.
- Present a transaction summary before installation.
- Apply the transaction through the system package manager.
- Report completion, failures, and whether a reboot is required.

No ISO download, reinstall, partition operation, or user-data reset belongs in this path.

### Redro desktop and application updates
Redro-owned shell files, native host, themes, and applications are shipped as versioned packages in a signed Redro repository. They update independently of the installation image.

### Desktop editions
Desktop choices are package groups or metapackages, not separate operating-system images. The edition manager can offer LXQt and future desktop options, calculate package additions/removals, show disk requirements, and ask for approval. It must not silently remove the current working desktop before the replacement is ready.

A desktop switch may require logging out or rebooting, but not reinstalling Redro OS.

### Major release transitions
Use supported package upgrades and migration steps where possible. Before a major transition, check disk space, package conflicts, repository compatibility, and required migrations. If the upgrade is not safely supported, explain why and offer a separately labeled recovery/fresh-install path. Do not disguise an ISO reinstall as a routine update.

## Proposed architecture
- **Repository layer:** signed Arch-compatible repositories for upstream and Redro packages.
- **Transaction engine:** libalpm/pacman performs package resolution, signature checks, downloads, and transactions. Avoid writing a second package manager.
- **Graphical updater:** lightweight native Qt 6 interface integrated with XFCE that checks, displays package counts/download size, requests approval, shows progress, and reports outcomes.
- **Privileged boundary:** a narrowly scoped system service with polkit authorization. The UI sends structured operations only; it never sends shell commands, arbitrary executable paths, or arbitrary package-manager flags.
- **Scheduling:** manual check by default initially; optional low-frequency checks can be added later. Do not keep a heavyweight daemon running.
- **Recovery:** preserve package-manager logs, detect interrupted transactions, and provide clear recovery guidance. A future snapshot/rollback feature must be designed for the selected filesystem and storage budget; do not promise atomic rollback on ext4.

## Security requirements
- Verify repository database and package signatures.
- Use trusted repository configuration; never use TrustAll for production repositories.
- Serialize package transactions and detect an active package-manager lock.
- Require explicit user approval before installing, removing, or switching desktop packages.
- Do not allow arbitrary package names, flags, scripts, or command strings from the web UI to reach a privileged process.
- Do not expose root filesystem access through the desktop bridge.
- Handle power loss and interrupted transactions safely.
- Never remove the running desktop/session components without a clear transition plan.

## Low-memory requirements
- Do not run a permanent heavyweight update daemon.
- Run checks on demand or through a lightweight scheduled trigger.
- Stream progress rather than loading full package metadata or logs into the native Qt UI.
- Make update downloads resumable where the package manager supports it.
- Keep the updater UI responsive on 2 GB RAM systems.

## Current implementation status
- The native Qt Control Center has an Arabic/English update dashboard that treats each software source independently.
- Arch packages are checked with `pacman-contrib` `checkupdates`; its documented no-updates exit status is handled separately from a real check failure.
- Flatpak checks configured remotes with `flatpak remote-ls --updates`, offers `flatpak update`, and provides an explicit Flathub system-remote setup action.
- Snap is detected and checked only when `snapd` is installed and configured. Redro does not silently install the non-native Snap daemon.
- AUR checks are available only when the user already has `paru` or `yay`. AUR is clearly marked as community build scripts, not an official signed repository; updates require review.
- AppImage is identified as a portable format without one universal update index. Each image must use its publisher's verified update mechanism.
- An unavailable, failed, or unchecked source is shown as unknown/not checked, never as up to date. A clean Arch result is not described as a complete system-wide security result.
- The ISO package profile and Redro package now include Flatpak and `fuse2` for Flatpak and AppImage compatibility. Flathub is enabled by the user from the update page rather than contacted silently during installation.
- Installation remains an explicit user action. Arch upgrades open the fixed `pkexec pacman -Syu` transaction; Flatpak and optional Snap/AUR updates use their own package managers.
- A dedicated signed Redro binary package repository, automatic Redro package releases, complete graphical transaction progress, signed per-release changelog feed, rollback, and edition manager remain **not implemented**. Redro source/releases are linked through GitHub and are not falsely advertised as a configured package repository.
- The current native bridge intentionally has no general privileged package-installation method. Source-specific package managers perform their own transactions; do not pass arbitrary command strings from remote sources into privileged services.

## Acceptance criteria
- Routine updates never fetch an ISO.
- A normal update downloads only package metadata and package archives required for the transaction.
- The user can inspect and approve changes before installation.
- A failed transaction reports a useful error and does not claim success.
- Optional desktop editions can be installed or switched without reinstalling the base system.
- A fresh ISO is needed only for first installation, recovery, or an explicitly documented exceptional migration.
