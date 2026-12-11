from pathlib import Path
import xml.etree.ElementTree as ET

root = Path(__file__).resolve().parents[1]
packages = (root / "iso/profile/packages.x86_64").read_text().splitlines()
helpers = (root / "iso/profile/airootfs/etc/skel/.config/xfce4/helpers.rc").read_text()
mimeapps = (root / "iso/profile/airootfs/etc/skel/.config/mimeapps.list").read_text()
xsettings_path = root / "iso/profile/airootfs/etc/skel/.config/xfce4/xfconf/xfce-perchannel-xml/xsettings.xml"
native_host = (root / "native/host/src/main.cpp").read_text()
xsettings = ET.parse(xsettings_path).getroot()

assert "nemo" in packages, "Nemo package is missing"
assert "papirus-icon-theme" in packages, "Papirus icon theme package is missing"
assert "FileManager=nemo" in helpers, "XFCE preferred file manager is not Nemo"
assert "inode/directory=nemo.desktop" in mimeapps, "XDG folder association is not Nemo"
assert '{"Nemo file manager", "nemo"}' in native_host, "Control Center must launch Nemo"
assert '{"File manager", "thunar"}' not in native_host, "Control Center must not route the file manager action to Thunar"

icon_theme = xsettings.find("./property[@name='Net']/property[@name='IconThemeName']")
assert icon_theme is not None and icon_theme.attrib.get("value") == "Papirus-Dark", "Papirus-Dark is not selected"

print("Redro XFCE defaults: Nemo launch integration and Papirus-Dark configuration passed.")
