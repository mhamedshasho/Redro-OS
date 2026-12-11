# Redro OS Architecture

## 1. Product boundary

Redro OS is a real Arch Linux-based operating system. The website is documentation and download delivery only; it is not the operating system and must never simulate a booted desktop.

The installed system must use native Linux components for hardware, processes, permissions, files, networking, and package management. Do not ship an HTML/CSS/JavaScript desktop shell or a WebKit-based desktop as the production interface.

## 2. Current desktop foundation

The current live-session foundation is XFCE on X11. XFCE provides the real desktop session, panel, window manager, file manager, and settings. Conky supplies three independent native desktop gadgets inspired by Windows 7: a clock/date, a live CPU/memory/disk monitor, and a calendar. Each uses a normal XFCE window so the user can move it independently; window-manager controls allow minimizing and closing each gadget. Redro's own native control-center application is developed alongside it. Keep this baseline usable; do not replace it with a browser mockup.

## 3. Target Redro frontend

The production desktop environment is XFCE. Redro's optional control center is a native Qt 6 Widgets application integrated with XFCE and Linux desktop-entry APIs.

The HTML/CSS/JavaScript prototype is reference material only. It may help communicate layout ideas, but it is not production UI and must not be installed or launched as the operating-system desktop.

## 4. Backend layers

### Linux platform layer
Arch Linux, systemd, kernel, drivers, NetworkManager, PipeWire, filesystem, and pacman remain responsible for platform operations.

### Redro native host
XFCE owns the desktop session, panel, window management, and core desktop services. The native Qt 6 Redro Control Center provides Redro navigation and a unified, searchable settings hub inspired by Windows Settings while invoking supported native Linux services. The target categories and implementation constraints are defined in [CONTROL_CENTER_PARITY.md](CONTROL_CENTER_PARITY.md).

### Bridge core
The Rust bridge core validates bounded, versioned requests and responses. It must expose only explicit methods with exact parameter schemas. It must not provide a general shell, arbitrary command execution, or unrestricted filesystem access.

### Privileged operations
Package installation, partitioning, account changes, and power operations require separately designed authorization boundaries, explicit confirmation, and auditable narrow interfaces. They are not part of the initial unprivileged bridge.

## 5. Security requirements

- Treat all UI-originated values as untrusted.
- Validate protocol version, request ID, method, parameters, and message size.
- Resolve applications only through the installed desktop-entry catalog.
- Never accept shell commands or executable paths from the UI.
- Keep privileged operations outside the unprivileged desktop process.
- Avoid collecting unnecessary personal data.

## 6. Performance requirements

- Measure idle memory and CPU on actual hardware.
- Avoid unnecessary background polling and animations.
- Keep the shell responsive on modest hardware.
- Do not publish RAM or hardware compatibility claims without measurements.

## 7. Build and release policy

ISO generation is paused until the native frontend and backend milestones are complete and reviewed. GitHub Actions must not generate, upload, or publish ISO files during this phase. Actions are limited to useful build, package, and website deployment work; automated test workflows are not used. The project owner performs all real testing.

An ISO can be re-enabled only after the frontend/backend completion gate is explicitly approved.
