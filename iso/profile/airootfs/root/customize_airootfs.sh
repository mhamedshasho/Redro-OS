#!/usr/bin/env bash
set -euo pipefail

calamares_package="/root/redro-installer.pkg.tar.zst"
redro_package="/root/redro-os.pkg.tar.zst"

if [[ ! -s "$calamares_package" ]]; then
  printf '%s\n' "Redro installer package is missing from the live-image build." >&2
  exit 1
fi

if [[ ! -s "$redro_package" ]]; then
  printf '%s\n' "Redro OS package is missing from the live-image build." >&2
  exit 1
fi

pacman -U --noconfirm --nodeps "$calamares_package" "$redro_package"
rm -f "$calamares_package" "$redro_package"
