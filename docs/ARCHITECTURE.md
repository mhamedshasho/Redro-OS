# Redro OS Architecture

## 1. System layers

### Linux base
Arch Linux provides the kernel, systemd, drivers, package management, networking, and standard Linux userspace.

### Display and window management
The first prototype will evaluate a lightweight X11 session with Openbox. A Wayland session may be evaluated later, but should not be added until hardware compatibility and memory costs are measured.

### Redro desktop
The desktop is a web-based interface built with HTML, CSS, and JavaScript. It must not run a separate Electron process for every application.

The first UI prototype is intentionally separate from privileged operating-system operations. It can demonstrate the launcher, desktop layout, and application catalog without pretending that browser code can safely manage the host system.

### System bridge
A small native service will expose a narrow, documented set of operations to the desktop. It must:
- Validate every request.
- Enforce permissions and user confirmation.
- Never expose a general-purpose root shell to the UI.
- Keep privileged operations out of browser JavaScript.
- Log security-relevant actions without collecting unnecessary personal data.

### Native applications
Normal Linux applications remain first-class citizens. Redro is a desktop environment, not a replacement for the Linux application ecosystem.

## 2. Memory strategy

- Start only essential services.
- Avoid Electron where a native application or shared web runtime is practical.
- Load desktop panels and app views only when needed.
- Suspend inactive web app views when safe.
- Avoid background polling and unnecessary animations.
- Provide a reduced-effects mode.
- Measure idle, launcher, browser, and multitasking memory separately.

No RAM usage target is considered achieved until it has been measured on actual hardware.

## 3. Low-memory mode

A simplified mode is planned for machines with 2 GB RAM, but support must be validated. It may disable optional effects, live previews, and nonessential background components. It must not silently promise that every modern web application will run well on that hardware.

## 4. Security boundaries

The desktop UI is untrusted input. All system operations must pass through a small native bridge with explicit allowlisted methods and permission checks. File access must be scoped and user-visible.

## 5. Installer and image

The planned image builder is Archiso. The first installer milestone will focus on a reproducible bootable live image. A graphical installer such as Calamares is a later milestone, after the live environment and partitioning strategy are stable.

Initial filesystem target: ext4. UEFI is the first validation target; legacy BIOS support will be tested separately.

## 6. Key architectural decision

Do not embed the entire operating system inside a browser. The Linux system remains responsible for hardware, processes, permissions, and files. The Redro web interface is only the desktop shell and must communicate with the host through a constrained native interface.
