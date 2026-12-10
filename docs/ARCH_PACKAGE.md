# Arch Linux package

The native desktop host is packaged separately from the browser preview.

## Build

From an Arch Linux x86_64 system with the Arch base development tools installed:

```bash
cd native/host
makepkg --syncdeps --cleanbuild
```

The package build checks out the exact source commit pinned in `PKGBUILD`, builds the Rust bridge static library, compiles the GTK4/WebKitGTK host, and installs the local desktop shell.

## Install

```bash
sudo pacman -U redro-os-*.pkg.tar.zst
```

Launch **Redro Desktop** from the desktop environment's application menu, or run:

```bash
redro-host
```

Installed paths:

- Executable: `/usr/bin/redro-host`
- Desktop entry: `/usr/share/applications/redro.desktop`
- Desktop shell: `/usr/share/redro/desktop/prototype/`

This package adds Redro as an application inside an existing graphical Linux session. It does not yet install a complete desktop session, display manager, bootloader, or operating system image.

## Build artifact

The GitHub Actions workflow named **Arch Linux package** builds an x86_64 package and uploads it as a workflow artifact when the relevant source or packaging files change.

The package recipe pins an exact source commit. When publishing a new package revision, update that commit in `PKGBUILD` after the required source changes have landed.
