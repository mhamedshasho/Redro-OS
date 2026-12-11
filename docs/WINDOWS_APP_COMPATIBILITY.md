# Windows application compatibility — planned Redro feature

Redro OS is a Linux distribution. Windows applications are not converted into Linux binaries. The project plans an optional compatibility stack, but it is **not included in the current ISO package list and is not yet a shipped Redro feature**.

## Planned components

- **Wine:** compatibility runtime for Windows desktop applications.
- **Bottles:** optional graphical manager for isolated Wine prefixes and per-application configuration.
- **Winetricks:** optional installation of runtime components required by a particular application.
- **DXVK:** Direct3D 9/10/11 translation to Vulkan where the GPU and driver support Vulkan.
- **VKD3D-Proton:** Direct3D 12 translation through Vulkan, mainly for compatible games.
- **Proton:** Steam-oriented compatibility runtime, not a universal desktop application runtime.

## Current repository facts

The Archiso pacman.conf includes the [multilib] repository section. However, the current iso/profile/packages.x86_64 list does not include wine, winetricks, bottles, dxvk, or vkd3d-proton. Therefore the current live image does not provide these tools by default. The plan is to make the compatibility stack optional so users who do not need Windows applications do not pay the ISO size, disk, and maintenance cost.

On a normal Arch Linux installation, Wine can be installed from the distribution's enabled repositories using current package instructions. Do not treat those manual Arch commands as a Redro graphical feature or proof that Redro has implemented a supported package manager.

## Graphics paths

WineD3D can translate Direct3D calls through OpenGL. DXVK and VKD3D-Proton require a Vulkan-capable GPU and working Vulkan drivers. They cannot add Vulkan support to hardware that lacks it.

The legacy Radeon X1500 target is not suitable for modern Vulkan-based DXVK/VKD3D paths. Some older or lightweight applications may work through WineD3D/OpenGL, but modern 3D games may be limited or unsupported.

## Compatibility limits

Wine compatibility is application-, version-, dependency-, and driver-specific. Applications requiring Windows kernel drivers, certain anti-cheat systems, or unsupported Windows services may not work and may require a Windows virtual machine or native Windows. Never promise that all Windows programs or games will run.

## Integration and safety requirements

- Keep each application in its own Wine prefix/Bottle.
- Detect installed tools and expose installed applications through normal desktop entries.
- Do not silently execute downloaded EXE files.
- Do not pass arbitrary shell commands or paths from the UI to privileged processes.
- Ask before installing dependencies or Windows runtime components.
- Publish compatibility claims only after testing the exact application version and recording the result.
