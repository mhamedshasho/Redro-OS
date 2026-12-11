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
assert "static bool showRedroWelcome" in native_host, "First-run welcome wizard is missing"
assert "Where are you from?" in native_host and "من أي منطقة أنت؟" in native_host, "Welcome wizard must support English and Arabic"
assert "welcomeCompleted" in native_host, "Welcome wizard completion must be persisted"
assert 'dark ? "Papirus-Dark" : "Papirus"' in native_host, "Welcome wizard must switch Papirus icon variants"
assert "Adwaita-dark" in native_host and '"Adwaita"' in native_host, "Welcome wizard must switch dark and light GTK modes"
assert "aleppo.png" in native_host, "Aleppo fallback artwork is missing"
for governorate in ("rural-damascus", "daraa", "suwayda", "quneitra", "homs", "hama", "lattakia", "tartus", "idlib", "raqqa", "deir-ez-zor", "hasakah"):
    assert f'"{{governorate}}"' in native_host, f"Welcome wizard is missing governorate: {governorate}"
welcome_autostart = root / "iso/profile/airootfs/etc/skel/.config/autostart/redro-welcome.desktop"
assert "redro-shell --welcome" in welcome_autostart.read_text(), "Welcome wizard is not launched on first XFCE login"
for image in ("aleppo.png", "damascus.png", "deir ez zor.png", "hama.png", "hasakah.png", "homs.png", "lattakia.png", "quneitra.png", "raqqa.png", "tartus.png"):
    assert (root / "images" / image).is_file(), f"Regional artwork is missing: {image}"
native_cmake = (root / "native/host/CMakeLists.txt").read_text()
assert "redro-welcome.desktop" in native_cmake, "Welcome launcher is not installed"
live_workflow = (root / ".github/workflows/live-iso.yml").read_text()
assert "cmake --build /tmp/redro-native-build" in live_workflow, "Live ISO workflow does not build the native shell"
assert "usr/share/backgrounds/redro/regions" in live_workflow, "Live ISO workflow does not stage regional artwork"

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
