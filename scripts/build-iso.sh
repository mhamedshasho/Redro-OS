#!/usr/bin/env bash
set -euo pipefail

REPO_ROOT="$(git -C "$(dirname "$0")/.." rev-parse --show-toplevel)"
BRANCH="${REDRO_BUILD_REF:-$(git -C "$REPO_ROOT" branch --show-current)}"
OUT_DIR="${REDRO_ISO_OUT:-$REPO_ROOT/out}"
WORK_DIR="${REDRO_ISO_WORK:-/tmp/redro-iso-build}"
PROFILE_DIR="$WORK_DIR/profile"
PACKAGE_DIR="$WORK_DIR/package"
LOCAL_REPO="$WORK_DIR/repo"

if [[ "$EUID" -ne 0 ]]; then
    exec sudo -E env REDRO_BUILD_REF="$BRANCH" REDRO_ISO_OUT="$OUT_DIR" REDRO_ISO_WORK="$WORK_DIR" bash "$0" "$@"
fi

for command in mkarchiso makepkg repo-add runuser git; do
    command -v "$command" >/dev/null 2>&1 || {
        printf 'Missing command: %s\n' "$command" >&2
        printf 'Install Archiso build tools with: sudo pacman -S --needed archiso base-devel git cmake ninja gcc pkgconf qt6-base glib2 zram-generator pacman-contrib syslinux xorriso\n' >&2
        exit 1
    }
done

for file in "$REPO_ROOT/file_000000000d5482128af9d40d6d2cf02a.png" "$REPO_ROOT/images (2).jpeg"; do
    [[ -s "$file" ]] || {
        printf 'Required project asset is missing: %s\n' "$file" >&2
        exit 1
    }
done

id redro-builder >/dev/null 2>&1 || useradd --create-home --shell /bin/bash redro-builder
rm -rf "$WORK_DIR"
install -d -o redro-builder -g redro-builder "$PACKAGE_DIR"
install -d "$LOCAL_REPO" "$OUT_DIR"

cp "$REPO_ROOT/native/host/PKGBUILD" "$PACKAGE_DIR/PKGBUILD"
chown redro-builder:redro-builder "$PACKAGE_DIR/PKGBUILD"
runuser -u redro-builder -- env REDRO_BUILD_REF="$BRANCH" bash -lc "cd '$PACKAGE_DIR' && makepkg --cleanbuild --noconfirm"

cp "$PACKAGE_DIR"/*.pkg.tar.zst "$LOCAL_REPO/"
repo-add "$LOCAL_REPO/redro-local.db.tar.gz" "$LOCAL_REPO"/*.pkg.tar.zst

cp -a "$REPO_ROOT/iso/profile" "$PROFILE_DIR"
{
    printf '%s\n' '[redro-local]' 'SigLevel = Optional DatabaseOptional' "Server = file://$LOCAL_REPO" ''
    cat "$PROFILE_DIR/pacman.conf"
} > "$PROFILE_DIR/pacman.conf.new"
mv "$PROFILE_DIR/pacman.conf.new" "$PROFILE_DIR/pacman.conf"

install -d "$PROFILE_DIR/airootfs/usr/share/backgrounds/redro"
install -d "$PROFILE_DIR/airootfs/usr/share/pixmaps"
install -d "$PROFILE_DIR/airootfs/usr/share/redro/branding"
install -m 0644 "$REPO_ROOT/file_000000000d5482128af9d40d6d2cf02a.png" "$PROFILE_DIR/airootfs/usr/share/backgrounds/redro/redro-wallpaper.png"
install -m 0644 "$REPO_ROOT/file_000000000d5482128af9d40d6d2cf02a.png" "$PROFILE_DIR/airootfs/usr/share/pixmaps/redro-logo.png"
install -m 0644 "$REPO_ROOT/images (2).jpeg" "$PROFILE_DIR/airootfs/usr/share/redro/branding/redro-icon-sheet.jpeg"

install -d "$PROFILE_DIR/airootfs/etc/systemd/system/multi-user.target.wants"
ln -sf /usr/lib/systemd/system/NetworkManager.service "$PROFILE_DIR/airootfs/etc/systemd/system/multi-user.target.wants/NetworkManager.service"
ln -sf /usr/lib/systemd/system/redro-live-user-setup.service "$PROFILE_DIR/airootfs/etc/systemd/system/multi-user.target.wants/redro-live-user-setup.service"

mkarchiso -v -w "$WORK_DIR/archiso-work" -o "$OUT_DIR" "$PROFILE_DIR"
find "$OUT_DIR" -maxdepth 1 -type f -name '*.iso' -print -exec sha256sum {} \;

printf '\nBuild complete. ISO output: %s\n' "$OUT_DIR"
