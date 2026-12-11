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
- **Graphical updater:** lightweight GTK-native or Redro-shell interface that checks, displays package counts/download size, requests approval, shows progress, and reports outcomes.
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
- Stream progress rather than loading full package metadata or logs into the WebKit UI.
- Make update downloads resumable where the package manager supports it.
- Keep the updater UI responsive on 2 GB RAM systems.

## Current implementation status
- The rolling `redro-testing` repository publishes the `redro-os` package independently of ISO builds.
- The package workflow publishes `redro-update.json` with the package version, archive filename, byte size, SHA-256, source commit, and a commit-linked summary. This is machine-readable release metadata for the future updater; it is not itself a trusted signature.
- The package workflow verifies that the package installs in its Arch build container and that the expected Redro files and repository configuration are present.
- The current native Control Center displays the installed Redro version and update channel, but it does not yet perform update checks or install transactions.
- The graphical updater, narrowly scoped privileged service, repository signing/trusted-key provisioning, installer integration, edition manager, and upgrade/recovery flows are **not implemented yet**. The current native bridge intentionally has no package-installation method. Add package operations only after the privileged boundary and authorization design are implemented and reviewed.

## Disk-space and data-preservation policy
- Routine updates must not download or replace the ISO. They download repository metadata and the package archives required by the package manager transaction.
- Show the estimated download size and required free space before approval. Refuse to start when the transaction cannot safely fit; never silently fill the system partition.
- Package managers generally download complete changed package archives rather than guaranteed byte-level deltas. Do not promise delta-only downloads unless a delta transport is implemented and verified.
- Preserve `/home`, user documents, application data, and user configuration during routine updates. Package upgrades may replace package-owned files under system directories; configuration migrations must be explicit and preserve user-modified files.
- Do not automatically delete the user's ISO, personal files, application data, or arbitrary files to make room.
- After a successful transaction, offer conservative package-cache cleanup that retains the two newest cached versions where available. Cache cleanup is optional, must be explained, and must never be confused with uninstalling applications.
- Do not automatically remove packages merely because a new release no longer uses them. Show orphan candidates separately and require confirmation after checking dependencies.
- Keep sufficient free space for package extraction, temporary files, and initramfs generation; the download size alone is not the required free-space estimate.

## Acceptance criteria
- Routine updates never fetch an ISO.
- A normal update downloads only package metadata and package archives required for the transaction.
- The user can inspect and approve changes before installation.
- A failed transaction reports a useful error and does not claim success.
- Optional desktop editions can be installed or switched without reinstalling the base system.
- A fresh ISO is needed only for first installation, recovery, or an explicitly documented exceptional migration.
