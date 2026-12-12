# Redro Control Center — System Settings Parity

## Product direction

Redro Control Center should provide the breadth and discoverability users expect from Windows Settings, without copying Windows internals or pretending Linux has identical services. Redro remains an Arch Linux system using KDE Plasma/X11. Use native Linux settings tools and services where reliable; build Redro-native Qt surfaces when they provide a better unified workflow.

The goal is a complete, searchable system-control hub, not a collection of decorative buttons.

## Navigation model

Use a searchable, category-based settings layout with a persistent navigation rail and responsive content area. Keep Redro charcoal/black, crimson, and white design tokens; support Arabic RTL and English LTR. Each page needs loading, empty, unavailable, error, and confirmation states as appropriate.

### 1. System
- Display: monitors, resolution, refresh rate, scaling, orientation.
- Sound: output/input devices, volume, mute, per-device selection.
- Notifications and focus/do-not-disturb.
- Power, battery, sleep, lid behavior when supported.
- Storage usage and removable storage.
- Multitasking, workspaces, window behavior.
- About: OS version, kernel, CPU, memory, graphics, firmware, device identifiers where safe.

### 2. Bluetooth & devices
- Bluetooth adapter state and paired devices.
- Printers and scanners.
- Mouse, keyboard, touchpad, touch/pen where available.
- USB and removable devices.
- Device status and troubleshooting.
- If hardware or a service is absent, show a clear unavailable explanation rather than a fake toggle.

### 3. Network & internet
- Wi-Fi and Ethernet connections.
- VPN and proxy configuration.
- Hotspot only when supported by hardware and NetworkManager.
- Connection details, IP/DNS information, connectivity status.
- Prefer NetworkManager APIs/tools; never expose arbitrary shell input.

### 4. Personalization
- Redro Dark/Light and accent/color options.
- Wallpaper and lock/login appearance where supported.
- GTK themes, icons, fonts, cursor.
- Desktop icons, panel/taskbar layout, widgets.
- Window decorations, effects, and workspace behavior.

### 5. Apps
- Installed application list, search, categories, launch.
- Default applications and file/protocol associations.
- Startup applications and permissions where supported.
- Optional system components and package installation/removal through a dedicated authorized package workflow.
- Specialist apps remain user choice and must not be forced into the default ISO.

### 6. Accounts
- Current account details and session options.
- Login and autologin configuration where appropriate.
- User and group administration only through a dedicated privileged tool with polkit authorization and explicit confirmation.
- Never edit account databases directly from the unprivileged Qt process.

### 7. Time & language
- Date/time and timezone.
- Regional formats and locale.
- Keyboard layouts, input methods, and language preferences.
- Arabic RTL and English LTR behavior.

### 8. Gaming
- Game mode/performance profile only if a real supported service is installed.
- Controller/device setup and graphics-driver information.
- Do not bundle Steam, Lutris, Heroic, or other game launchers by default.

### 9. Accessibility
- Text scaling, contrast, cursor size, keyboard navigation.
- Screen reader and visual/audio alerts.
- Sticky/filter keys and pointer assistance where supported.
- Ensure settings remain operable without a mouse.

### 10. Privacy & security
- Screen lock and session privacy.
- Application permissions where the platform exposes them.
- Firewall status and configuration through a supported firewall service.
- Security/update status and recovery guidance.
- No silent privileged changes; require explicit user authorization.

### 11. System updates
- Repository update status and package list.
- Transaction preview, explicit approval, progress, result, and history.
- Signed Redro repository and rollback only after the infrastructure is implemented and tested.

## Implementation rules

1. Inventory the actual binaries, services, D-Bus interfaces, and package dependencies before adding a setting.
2. Prefer supported native APIs over parsing human-readable command output.
3. Keep privileged operations outside the unprivileged Control Center; use a narrowly scoped polkit-authorized helper.
4. Every visible control must either perform a real action or clearly state why it is unavailable.
5. Never add a toggle that only changes UI state without changing the system.
6. Use asynchronous operations with timeouts; do not block the UI during hardware or network operations.
7. Preserve existing KDE Plasma compatibility and avoid pulling in a second desktop environment.
8. Test every category in a live KDE Plasma session, including missing hardware, permission denial, service failure, small displays, keyboard navigation, Arabic RTL, and English LTR.
9. Keep ISO generation tied to successful native and package builds; do not publish an ISO until the complete image build and artifact upload succeed.

## Application policy

Wine and Bottles are the only Windows-compatibility products in the current product scope. They are optional user-installed components, not default ISO packages. Do not add Winetricks, Steam, game launchers, creative suites, IDEs, or other specialist software to the base installation unless the project owner makes a separate decision.

## Current gap

The current Control Center has Overview, Applications, Desktop Widgets, Desktop Settings, and Software Updates. Desktop Settings still launches KDE panels for many system functions, but the Personalization category now includes native Redro Dark/Light KDE color schemes, GTK 3/4 theme preference integration, and a Redro wallpaper gallery that scans installed Redro and KDE wallpaper directories and supports choosing a custom image. These additions are implemented in the current development branch; CI and live-session verification are still required. Other categories remain a mixture of native status views, real external settings tools, and clearly identified gaps. This document remains the target specification, not a claim that every listed feature is implemented.
