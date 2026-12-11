# Windows application compatibility — planned Redro feature

Redro OS is a Linux distribution. Windows applications are not converted into Linux binaries. The project plans an optional compatibility stack, but it is **not included in the current ISO package list and is not yet a shipped Redro feature**.

## Planned components

- **Wine:** compatibility runtime for Windows desktop applications.
- **Bottles:** optional graphical manager for isolated Wine prefixes and per-application configuration.

## Current repository facts

The Archiso pacman.conf includes the [multilib] repository section. However, the current iso/profile/packages.x86_64 list does not include wine or bottles. Therefore the current live image does not provide these tools by default. The project scope is limited to Wine and Bottles as optional user-installed components; neither is forced into the default ISO.

On a normal Arch Linux installation, Wine can be installed from the distribution's enabled repositories using current package instructions. Do not treat those manual Arch commands as a Redro graphical feature or proof that Redro has implemented a supported package manager.

## Graphics paths

Wine's graphics compatibility depends on the application's requirements, Wine version, GPU, and available Linux graphics drivers. Older or lightweight applications may work on more modest hardware; compatibility is never guaranteed.

The legacy Radeon X1500 target is not suitable for modern Vulkan-based DXVK/VKD3D paths. Some older or lightweight applications may work through WineD3D/OpenGL, but modern 3D games may be limited or unsupported.

## Compatibility limits

Wine compatibility is application-, version-, dependency-, and driver-specific. Applications requiring Windows kernel drivers, certain anti-cheat systems, or unsupported Windows services may not work and may require a Windows virtual machine or native Windows. Never promise that all Windows programs or games will run.

## Integration and safety requirements

- Keep each application in its own Wine prefix/Bottle.
- Detect installed tools and expose installed applications through normal desktop entries.
- Do not silently execute downloaded EXE files.
- Do not pass arbitrary shell commands or paths from the UI to privileged processes.
- Ask before installing Wine, Bottles, or application-specific runtime components.
- Publish compatibility claims only after testing the exact application version and recording the result.
