#!/usr/bin/env bash
# shellcheck disable=SC2034

iso_name="redro"
iso_label="REDRO_20265"
iso_publisher="Redro Project"
iso_application="Redro OS Live Desktop"
iso_version="2026.5"
install_dir="redro"
bootmodes=('bios.syslinux' 'uefi.systemd-boot')
pacman_conf="pacman.conf"
airootfs_image_type="squashfs"
airootfs_image_tool_options=('-comp' 'xz' '-b' '1M')
file_permissions=(
  ["/usr/local/libexec/redro-live-user-setup"]="0:0:755"
  ["/usr/local/bin/redro-wallpaper-init"]="0:0:755"
  ["/usr/local/bin/redro-plasma-branding"]="0:0:755"
  ["/usr/local/bin/redro-hardware-scan"]="0:0:755"
  ["/usr/local/bin/redro-installer"]="0:0:755"
  ["/etc/skel/Desktop/Install-Redro-OS.desktop"]="0:0:755"
)
