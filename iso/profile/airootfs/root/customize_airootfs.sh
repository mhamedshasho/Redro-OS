#!/usr/bin/env bash
set -euo pipefail

package="/root/redro-installer.pkg.tar.zst"

if [[ ! -s "$package" ]]; then
  printf '%s\n' "Redro installer package is missing from the live-image build." >&2
  exit 1
fi

pacman -U --noconfirm --nodeps "$package"
rm -f "$package"
