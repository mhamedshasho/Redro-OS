#!/usr/bin/env bash
set -euo pipefail

repo_root="$(pwd)"
home_dir="${RUNNER_TEMP:-/tmp}/redro-xfce-smoke-home"
uid="$(id -u)"
session_log="${RUNNER_TEMP:-/tmp}/redro-xfce-session.log"
session_pid=""

cleanup() {
  pkill -TERM -u "$uid" -x xfce4-panel 2>/dev/null || true
  pkill -TERM -u "$uid" -x xfdesktop 2>/dev/null || true
  pkill -TERM -u "$uid" -x xfwm4 2>/dev/null || true
  pkill -TERM -u "$uid" -x xfce4-session 2>/dev/null || true
  if [[ -n "$session_pid" ]]; then
    wait "$session_pid" 2>/dev/null || true
  fi
}
trap cleanup EXIT

rm -rf "$home_dir"
mkdir -p "$home_dir/.config"
cp -a "$repo_root/iso/profile/airootfs/etc/skel/.config/xfce4" "$home_dir/.config/"
export HOME="$home_dir"
export XDG_CONFIG_HOME="$HOME/.config"
export XDG_DATA_HOME="$HOME/.local/share"
export XDG_CACHE_HOME="$HOME/.cache"
export XDG_SESSION_TYPE=x11
unset WAYLAND_DISPLAY

startxfce4 --replace >"$session_log" 2>&1 &
session_pid=$!

ready=0
for _ in $(seq 1 40); do
  if pgrep -u "$uid" -x xfce4-panel >/dev/null 2>&1 && pgrep -u "$uid" -x xfwm4 >/dev/null 2>&1; then
    ready=1
    break
  fi
  if ! kill -0 "$session_pid" 2>/dev/null; then
    cat "$session_log"
    exit 1
  fi
  sleep 1
done

if [[ "$ready" -ne 1 ]]; then
  cat "$session_log"
  pgrep -a -u "$uid" || true
  exit 1
fi

panel_size="$(xfconf-query -c xfce4-panel -p /panels/panel-1/size)"
menu_plugin="$(xfconf-query -c xfce4-panel -p /plugins/plugin-1)"
audio_plugin="$(xfconf-query -c xfce4-panel -p /plugins/plugin-9)"

[[ "$panel_size" == "42" ]]
[[ "$menu_plugin" == "applicationsmenu" ]]
[[ "$audio_plugin" == "pulseaudio" ]]

printf 'XFCE session: running\n'
printf 'XFCE window manager: running\n'
printf 'Redro panel size: %s\n' "$panel_size"
printf 'Application menu plugin: %s\n' "$menu_plugin"
printf 'Audio plugin: %s\n' "$audio_plugin"
