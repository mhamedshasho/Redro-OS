# Redro OS Update System

## Current behavior

The Control Center currently exposes **Check and install package updates**. It opens XFCE Terminal and runs:

`sudo pacman -Syu`

This updates packages from the repositories configured on the installed system. It is a basic terminal-backed entry point, not a graphical Redro updater.

## Not implemented yet

- Signed production Redro package repository.
- Signed release metadata and changelog feed.
- Graphical transaction preview and package list.
- Dedicated polkit-authorized update service.
- Update history and rollback/recovery UI.
- Redro-owned package release automation and repository promotion.

## Target architecture

Use Arch-compatible signed repositories and libalpm/pacman for package resolution and transactions. The native Qt updater should show available updates, changelogs, package additions/removals, download size, and restart requirements before requesting explicit authorization. A narrowly scoped privileged service must handle transactions; the UI must not send arbitrary shell commands or package-manager flags.

The ISO is an installation and recovery medium, not the routine update mechanism. Redro-owned themes, shell, widget helpers, and applications should ship as versioned packages and update in place once the signed repository is operational.

## Security requirements

- Verify repository database and package signatures.
- Do not use TrustAll for production repositories.
- Serialize transactions and detect active package-manager locks.
- Require explicit approval before package changes.
- Keep arbitrary shell execution outside the UI bridge.
- Report interrupted and failed transactions accurately.

## Acceptance criteria

- Routine updates never require a new ISO.
- User sees a transaction summary and changelog before approval.
- Package changes are signature-verified.
- Failure is reported without claiming success.
- Redro-owned packages update independently of the ISO.
