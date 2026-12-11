#!/usr/bin/env bash
# shellcheck disable=SC2034

iso_name="redro"
iso_label="REDRO_$(date --date="@${SOURCE_DATE_EPOCH:-$(date +%s)}" +%Y%m)"
iso_publisher="Redro Project"
iso_application="Redro OS Live Desktop"
# Release version is mirrored in /VERSION and uses calendar numbering.
iso_version="2026.1"
install_dir="redro"
bootmodes=('bios.syslinux' 'uefi.systemd-boot')
pacman_conf="pacman.conf"
airootfs_image_type="squashfs"
airootfs_image_tool_options=('-comp' 'xz' '-b' '1M')
file_permissions=(
  ["/etc/skel/Desktop/Install Redro OS.desktop"]="0:0:755"
  ["/root/customize_airootfs.sh"]="0:0:755"
  ["/usr/local/libexec/redro-live-user-setup"]="0:0:755"
  ["/usr/local/bin/redro-hardware-scan"]="0:0:755"
)
