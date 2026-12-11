#!/usr/bin/env python3
import xml.etree.ElementTree as ET
from pathlib import Path

profile = Path("iso/profile/airootfs/etc/skel/.config")
panel_config = profile / "xfce4/xfconf/xfce-perchannel-xml/xfce4-panel.xml"
root = ET.parse(panel_config).getroot()
if root.tag != "channel" or root.get("name") != "xfce4-panel":
    raise SystemExit("invalid XFCE panel channel")

panels = root.find("./property[@name='panels']")
if panels is None or panels.get("type") != "array":
    raise SystemExit("panel list is missing")

panel = panels.find("./property[@name='panel-1']")
if panel is None:
    raise SystemExit("panel-1 is missing")

ids_node = panel.find("./property[@name='plugin-ids']")
if ids_node is None:
    raise SystemExit("panel plugin list is missing")

plugin_ids = [value.get("value") for value in ids_node.findall("./value")]
if not plugin_ids or len(plugin_ids) != len(set(plugin_ids)):
    raise SystemExit("panel plugin IDs must be non-empty and unique")

plugins = root.find("./property[@name='plugins']")
if plugins is None:
    raise SystemExit("plugin definitions are missing")

definitions = {}
for item in plugins.findall("./property"):
    plugin_id = item.get("name", "").removeprefix("plugin-")
    if not plugin_id or item.get("type") != "string" or not item.get("value"):
        raise SystemExit("invalid plugin definition")
    definitions[plugin_id] = item

missing = sorted(set(plugin_ids) - set(definitions))
if missing:
    raise SystemExit("missing plugin definitions: " + ", ".join(missing))

required_plugins = {"applicationsmenu", "tasklist", "pager", "systray", "pulseaudio", "clock", "actions"}
configured = {item.get("value") for item in definitions.values()}
if not required_plugins.issubset(configured):
    raise SystemExit("required XFCE panel plugins are missing")

launchers = [item for item in definitions.values() if item.get("value") == "launcher"]
launcher_items = {
    value.get("value")
    for launcher in launchers
    for value in launcher.findall("./property[@name='items']/value")
}
expected_launchers = {"redro.desktop", "org.xfce.Thunar.desktop", "xfce4-terminal.desktop"}
if not expected_launchers.issubset(launcher_items):
    raise SystemExit("Redro, file manager, and terminal launchers must be present")

packages = set(Path("iso/profile/packages.x86_64").read_text().splitlines())
required_packages = {
    "xfce4-session", "xfce4-panel", "xfce4-settings", "xfdesktop", "xfwm4",
    "xfce4-appfinder", "xfce4-terminal", "xfce4-pulseaudio-plugin",
    "xfce4-screenshooter", "xfce4-taskmanager", "thunar", "conky",
}
missing_packages = sorted(required_packages - packages)
if missing_packages:
    raise SystemExit("required XFCE packages are missing: " + ", ".join(missing_packages))

autostart = profile / "autostart"
for widget in ("redro-clock.desktop", "redro-calendar.desktop", "redro-system.desktop"):
    if not (autostart / widget).is_file():
        raise SystemExit("missing Conky widget autostart entry: " + widget)

conky = profile / "conky"
for config_name in ("conky.conf", "calendar.conf", "system.conf"):
    if not (conky / config_name).is_file():
        raise SystemExit("missing Conky configuration: " + config_name)

for xml_file in (profile / "xfce4/xfconf/xfce-perchannel-xml").glob("*.xml"):
    ET.parse(xml_file)

print("XFCE profile: panel plugins, launchers, packages, Conky autostart, and XML are valid")
