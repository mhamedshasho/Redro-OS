from pathlib import Path
import re
import sys

root = Path(__file__).resolve().parents[1]
source_images = root / "images"
package = (root / "native/host/PKGBUILD").read_text(encoding="utf-8")
source = (root / "native/host/src/main.cpp").read_text(encoding="utf-8")

wallpapers = {
    "aleppo.png": "aleppo.png",
    "damascus.png": "damascus.png",
    "deir ez zor.png": "deir-ez-zor.png",
    "hama.png": "hama.png",
    "hasakah.png": "hasakah.png",
    "homs.png": "homs.png",
    "lattakia.png": "lattakia.png",
    "quneitra.png": "quneitra.png",
    "raqqa.png": "raqqa.png",
    "tartus.png": "tartus.png",
}

for source_name, installed_name in wallpapers.items():
    source_path = source_images / source_name
    if not source_path.is_file():
        raise SystemExit(f"Missing source wallpaper: {source_path}")
    package_line = f'images/{source_name}" "$pkgdir/usr/share/backgrounds/redro/{installed_name}"'
    if package_line not in package:
        raise SystemExit(f"PKGBUILD does not install {source_name} as {installed_name}")
    if f'"{installed_name}"' not in source:
        raise SystemExit(f"First-login setup does not reference {installed_name}")

required_regions = [
    "Aleppo", "Damascus", "Rural Damascus", "Homs", "Hama", "Latakia",
    "Tartus", "Idlib", "Deir ez-Zor", "Raqqa", "Hasakah", "Daraa",
    "As-Suwayda", "Quneitra",
]
for region in required_regions:
    if f'"{region}' not in source:
        raise SystemExit(f"Missing governorate option: {region}")

if 'applyWallpaper("redro-wallpaper.svg", "outside-syria")' not in source:
    raise SystemExit("Outside-Syria action does not select the Redro default wallpaper")
if '"/usr/share/backgrounds/redro/" + filename' not in source:
    raise SystemExit("Wallpaper destination directory is incorrect")

print(f"Validated {len(wallpapers)} packaged regional wallpapers and {len(required_regions)} governorate options.")
