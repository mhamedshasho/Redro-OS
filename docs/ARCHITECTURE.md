# Redro OS Architecture

## 1. Product boundary

Redro OS is a real Arch Linux-based operating system. The website is documentation and download delivery only; it is not the operating system and must never simulate a booted desktop.

The installed system must use native Linux components for hardware, processes, permissions, files, networking, and package management. Do not ship an HTML/CSS/JavaScript desktop shell or a WebKit-based desktop as the production interface.

## 2. Current desktop foundation

The current live-session foundation is native XFCE on X11. XFCE provides a working Linux desktop while Redro's own native desktop experience is developed and tested. Keep this baseline usable; do not replace it with a browser mockup.

## 3. Target Redro frontend

The Redro-branded frontend will be a native GTK4 application/shell integrated with the Linux desktop. It should use native widgets, desktop-entry integration, GTK accessibility, keyboard navigation, and system theme facilities.

The HTML/CSS/JavaScript prototype is reference material only. It may help communicate layout ideas, but it is not production UI and must not be installed or launched as the operating-system desktop.

## 4. Backend layers

### Linux platform layer
Arch Linux, systemd, kernel, drivers, NetworkManager, PipeWire, filesystem, and pacman remain responsible for platform operations.

### Redro native host
A native GTK application owns the Redro shell, lifecycle, navigation, application catalog, and user-facing system status. It must not depend on WebKit to render the production desktop.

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

ISO generation is paused until the native frontend and backend milestones are complete and reviewed. CI must not generate, upload, or publish ISO files during this phase. Website and source-code checks may continue.

An ISO can be re-enabled only after the frontend/backend completion gate is explicitly approved.
