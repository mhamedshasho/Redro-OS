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

sleep 2

query_panel_setting() {
  local property="$1"
  if ! xfconf-query -c xfce4-panel -p "$property"; then
    printf 'Failed to read XFCE panel property: %s\n' "$property" >&2
    xfconf-query -c xfce4-panel -lv >&2 || true
    cat "$session_log" >&2
    return 1
  fi
}

panel_size="$(query_panel_setting /panels/panel-1/size)"
menu_plugin="$(query_panel_setting /plugins/plugin-1)"
audio_plugin="$(query_panel_setting /plugins/plugin-9)"

printf 'Observed panel size: %s\n' "$panel_size"
printf 'Observed application menu plugin: %s\n' "$menu_plugin"
printf 'Observed audio plugin: %s\n' "$audio_plugin"

if [[ "$panel_size" != "42" || "$menu_plugin" != "applicationsmenu" || "$audio_plugin" != "pulseaudio" ]]; then
  printf 'XFCE panel configuration did not match the Redro profile.\n' >&2
  xfconf-query -c xfce4-panel -lv >&2 || true
  cat "$session_log" >&2
  exit 1
fi

printf 'XFCE session: running\n'
printf 'XFCE window manager: running\n'
printf 'Redro panel size: %s\n' "$panel_size"
printf 'Application menu plugin: %s\n' "$menu_plugin"
printf 'Audio plugin: %s\n' "$audio_plugin"
