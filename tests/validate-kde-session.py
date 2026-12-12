#!/usr/bin/env python3
from pathlib import Path

root = Path(__file__).resolve().parents[1]
packages = (root / "iso/profile/packages.x86_64").read_text().splitlines()
required = {"sddm", "plasma-desktop", "plasma-workspace", "kwin", "dolphin", "konsole", "systemsettings", "polkit-kde-agent"}
for package in required:
    if package not in packages:
        raise SystemExit(f"required KDE package missing: {package}")
forbidden = ("xfce", "xfdesktop", "xfwm", "xfconf", "xfce4", "nemo", "thunar", "startx", "xinit")
scan_roots = [root / "iso/profile", root / "native", root / "tests"]
for base in scan_roots:
    for path in base.rglob("*"):
        if not path.is_file() or path.name == "validate-kde-session.py":
            continue
        try: text = path.read_text().lower()
        except UnicodeDecodeError: continue
        for token in forbidden:
            if token in text:
                raise SystemExit(f"legacy desktop reference {token!r} remains in {path}")
link = root / "iso/profile/airootfs/etc/systemd/system/display-manager.service"
if not link.is_symlink() or link.readlink().as_posix() != "/usr/lib/systemd/system/sddm.service":
    raise SystemExit("display-manager.service is not linked to SDDM")
print("KDE Plasma profile: packages, SDDM link, and legacy-reference scan are valid")
