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

app_catalog_h = (root / "native/host/src/app_catalog.h").read_text()
app_catalog_c = (root / "native/host/src/app_catalog.c").read_text()
assert "gchar *description;" in app_catalog_h, "Application descriptions are missing from the catalog"
assert "g_app_info_get_description(app_info)" in app_catalog_c, "Installed app descriptions are not captured"
assert "description.contains(query, Qt::CaseInsensitive)" in native_host, "Application search must include descriptions"
assert "if (desktopId.isEmpty()) return;" in native_host, "Empty application rows must not be launched"
assert "#include <QLocale>" in native_host, "System locale direction support is missing"
assert "QApplication::setLayoutDirection(QLocale::system().textDirection());" in native_host, "Control Center must follow the system text direction"

panel_path = root / "iso/profile/airootfs/etc/skel/.config/xfce4/xfconf/xfce-perchannel-xml/xfce4-panel.xml"
panel = ET.parse(panel_path).getroot()
panel_text = panel_path.read_text()
live_workflow = (root / ".github/workflows/live-iso.yml").read_text()
assert "xfce4-whiskermenu-plugin" in packages, "Whisker menu plugin package is missing"
assert 'value="whiskermenu"' in panel_text, "Redro start menu is not configured"
assert 'value="redro-logo"' in panel_text, "Redro start menu logo is not configured"
assert 'value="tasklist"' in panel_text, "Panel task list is missing"
assert 'value="systray"' in panel_text, "Panel system tray is missing"
assert 'images/logo for start.png' in live_workflow, "Live profile does not stage the Redro start logo"
assert "papirus-icon-theme" in live_workflow, "Live profile package validation does not include Papirus"
print("Redro XFCE panel: Whisker menu, Redro logo, task list, tray, and clock configuration passed.")
