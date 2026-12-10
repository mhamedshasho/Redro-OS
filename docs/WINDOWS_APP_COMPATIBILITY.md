# Windows application compatibility

Redro OS remains a Linux distribution. Windows programs are supported through compatibility layers; they are not converted into Linux binaries.

## Recommended desktop approach

- **Wine** is the compatibility runtime for ordinary Windows desktop applications.
- **Bottles** is the recommended graphical manager for separate Wine environments (prefixes), dependencies, and per-app settings.
- **Winetricks** installs common Windows runtime components when an application requires them.
- **Proton** is preferred for many Windows games launched through Steam. It is not the default runtime for general desktop software.
- A Windows virtual machine is the fallback for software that needs Windows kernel drivers, unsupported anti-cheat, or features Wine cannot implement.

## Arch setup

The Redro pacman profile enables the Arch multilib repository so 32-bit Windows applications and Wine dependencies can be installed. On an installed Redro system, install the core runtime with:

```bash
sudo pacman -Syu
sudo pacman -S wine winetricks
```

Install Bottles from a trusted Flatpak remote if you want a graphical per-application manager. Keep each application in its own Bottle/prefix instead of sharing one global Wine prefix. Install only the runtime components the application actually needs.

## Graphics and older PCs

Wine's default WineD3D path translates Direct3D calls to OpenGL. DXVK translates Direct3D 9/10/11 to Vulkan, and VKD3D-Proton handles Direct3D 12 through Vulkan. These Vulkan paths need a working Vulkan-capable GPU and driver.

The legacy Radeon X1500 target does not provide the modern Vulkan support expected by DXVK/VKD3D. On that machine, use WineD3D/OpenGL for compatible older applications and expect modern 3D games to be limited or unsupported. Do not install DXVK expecting it to add Vulkan capability to unsupported hardware.

## Integration policy

Redro should detect installed Windows compatibility tools and expose Bottles/Wine-managed apps through normal desktop launchers. It must not silently run downloaded EXE files, execute arbitrary shell strings from the web UI, or install Windows components without user approval. Per-app prefixes and explicit user confirmation are required.

Compatibility is application-specific. Check the target application's current Wine/AppDB or Bottles reports before promising that it will work.
