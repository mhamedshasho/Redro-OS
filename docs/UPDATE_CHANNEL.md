# Redro OS update channel

## Goal

The ISO is the initial bootstrap medium. Routine Redro desktop and application updates are delivered as Arch packages through the rolling `redro-testing` repository. Changes to the native Control Center and Redro-owned desktop assets rebuild the `redro-os` package; they do not require a new ISO.

## Current channel

- Repository: `redro-testing`
- Package: `redro-os`
- Initial package version: `0.1.2`; CI assigns an increasing Arch package release revision to each build.
- Repository URL: `https://github.com/mhamedshasho/Redro-OS/releases/download/testing`
- Publishing: GitHub Actions rebuilds and installation-smoke-tests the package, then replaces the assets attached to the rolling `testing` prerelease. It also publishes `redro-update.json` with package version, archive size, SHA-256, source commit, and a commit-linked summary.
- Update command on an installed system with the repository configured and `redro-os` installed: `sudo pacman -Syu`.

## ISO integration

The ISO build now builds `redro-os` from the exact source commit, stages the package into the live image, and installs it through Pacman during image customization. The final ISO validation checks that the Redro executable, version file, and local Pacman package database entry are present.

The installed system inherits the Redro repository configuration from the image. Once installation is completed and network access is available, routine Redro package updates can be delivered through Pacman without downloading a replacement ISO.

## What updates without a new ISO

- Redro Control Center changes.
- Redro desktop defaults and XFCE configuration packaged by `redro-os`.
- Conky widgets, wallpaper, icons, and hardware inventory utility.
- Other files explicitly included in the `redro-os` package.

## Changes that may need special handling

- Linux kernel and firmware transitions.
- Bootloader, initramfs, and early-boot changes.
- Installer, partitioning, filesystem layout, or installed-system migration changes.
- Changes that require a recovery environment or cannot be safely applied to a running system.

The ISO remains a recovery/bootstrap medium. Package updates do not rebuild or replace an existing ISO.

## Security limitations

- The testing repository currently uses unsigned package/database metadata over HTTPS. The manifest's SHA-256 helps identify accidental corruption but does not authenticate the publisher.
- Package signing and trusted-key provisioning are required before a stable/public release.
- The current graphical updater, rollback, and recovery workflow are not implemented. Pacman is the current package transaction mechanism.
- Do not promise automatic rollback until it is implemented and tested.

## Planned update experience

1. Installer configures the Redro package repository and installs the `redro-os` package.
2. Redro Control Center displays installed version, available version, changelog, and download size.
3. User confirms an update.
4. Pacman performs a normal package transaction; no ISO download is involved.
5. The updater records the result and offers rollback/recovery guidance where supported.
