#!/usr/bin/env bash
# shellcheck disable=SC2034

iso_name="redro"
iso_label="REDRO_$(date --date="@${SOURCE_DATE_EPOCH:-$(date +%s)}" +%Y%m)"
iso_publisher="Redro Project"
iso_application="Redro OS Live Desktop"
iso_version="$(date --date="@${SOURCE_DATE_EPOCH:-$(date +%s)}" +%Y.%m.%d)"
install_dir="redro"
bootmodes=('bios.syslinux' 'uefi.systemd-boot')
pacman_conf="pacman.conf"
airootfs_image_type="squashfs"
airootfs_image_tool_options=('-comp' 'xz' '-b' '1M')
file_permissions=(
  ["/usr/local/libexec/redro-live-user-setup"]="0:0:755"
  ["/usr/local/bin/redro-hardware-scan"]="0:0:755"
  ["/usr/local/bin/redro-installer"]="0:0:755"
  ["/usr/local/bin/redro-widget-position-watch"]="0:0:755"
  ["/usr/local/bin/redro-display-init"]="0:0:755"
  ["/etc/skel/Desktop/Install-Redro-OS.desktop"]="0:0:755"
)
