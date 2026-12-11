# Redro OS update channel

## Goal

The ISO is the initial bootstrap medium. Routine Redro application updates are delivered as Arch packages through the rolling `redro-testing` repository. Changes to the native Control Center build and publish a package update; they do not trigger another ISO build. A tester should not need to download a new ISO for ordinary Control Center fixes.

## Current channel

- Repository: `redro-testing`
- Package: `redro-os`
- Initial package version: `0.1.2`; CI assigns an increasing package release revision to each build.
- Repository URL: `https://github.com/mhamedshasho/Redro-OS/releases/download/testing`
- Publishing: GitHub Actions rebuilds and installation-smoke-tests the package, then replaces the assets attached to the rolling `testing` prerelease. It also publishes `redro-update.json` with package version, archive size, SHA-256, source commit, and a commit-linked summary.
- Update command on an installed system with the repository configured and `redro-os` installed: `sudo pacman -Syu`.

The ISO remains a separate boot/install image. Package updates do not rebuild or replace an existing ISO.

## Important limitations

- The current project does not yet include an installer, so this channel is not yet a complete installed-system experience.
- The current testing repository accepts unsigned package/database metadata over HTTPS. The manifest's SHA-256 helps identify accidental corruption but does not authenticate the publisher. This is a temporary testing arrangement, not an acceptable stable/public release security model. Package signing and trusted-key provisioning are required before public stable deployment.
- Updates to the kernel, bootloader, initramfs, partitioning, or installation layout may need special handling. Some changes may require recovery media or a new ISO.
- The package contains the native Redro Control Center, XFCE defaults, Conky widgets, wallpaper and icons, hardware inventory command, and zram-generator configuration; it is not a full replacement for Arch Linux system repositories. Upstream Arch packages continue to receive system, kernel, and security updates through their own configured repositories.

## Planned update experience

1. Installer configures the Redro package repository and installs the `redro-os` package.
2. Redro Control Center displays installed version, available version, changelog, and download size.
3. User confirms an update.
4. Pacman performs a normal package transaction; no ISO download is involved.
5. The updater records the result and offers rollback/recovery guidance where supported.

Do not promise automatic rollback until it is implemented and tested.
