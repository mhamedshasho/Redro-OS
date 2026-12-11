# Redro OS — first live test guide

This image is intended for manual evaluation by the project owner. It includes a Calamares graphical installer, but the installer is still experimental and must be validated in a disposable virtual machine before any real-machine installation.

## 1. Get the image

1. Open the Redro OS GitHub repository and select Actions.
2. Open the latest successful Redro live ISO workflow run for the development branch.
3. Download the artifact named redro-live-x86_64-...
4. Extract the artifact and keep the ISO and matching SHA-256 file together.
5. Verify the checksum before writing the image to removable media.

On Linux, run:

    sha256sum -c redro-*.iso.sha256

If the checksum file names the ISO using a path, run the command from the directory containing that ISO or adjust only the filename in the checksum file.

## 2. Prepare removable media

Use a trusted ISO-writing utility. Writing an image erases the selected USB drive, so verify the target device carefully and back up anything on it first. Do not select an internal system disk.

## 3. Boot the live desktop

1. Connect the USB drive.
2. Open the computer's one-time boot-device menu.
3. Select the USB device in the intended firmware mode.
4. Choose Redro OS Live Desktop.
5. Allow the live session to start.

The next development image is being updated with a Redro-branded SVG wallpaper, Papirus-Dark icons, a first-session Welcome dialog, and a restricted passwordless launcher for the live-session installer. These changes are not runtime-verified until the new ISO has booted in a VM. The desktop includes an **Install Redro OS** shortcut and an Applications-menu entry. Open it to verify that the Calamares wizard starts and displays Redro branding. Do not write to a real computer's disk yet. Complete an installation only inside a disposable VM with a throwaway virtual disk and no host-disk passthrough.

## 4. Check the desktop

The Calamares **Locale** page asks you to choose the installed system's region and time zone. This is an installer configuration step, not an Arch boot requirement; choose the time zone for the machine where Redro will be installed. The live desktop itself should start without an interactive time-zone prompt.

- Does the display reach the XFCE desktop without a black screen or repeated restart?
- Do the mouse, keyboard, display resolution, and panel work?
- Does the applications menu open?
- Does Nemo open from the panel launcher and Applications menu?
- Do folder links open in Nemo by default?
- Does Thunar remain available as a fallback?
- Does Nemo browse local folders and removable media?
- Does the Redro Control Center launch from the applications menu?
- Does the application catalog populate and launch an application?
- Do the clock, calendar, and system-monitor widgets appear?
- Can the widgets be moved and closed?
- Do the Redro Dark/Light settings respond?
- Does the network indicator show the correct state?
- Can you connect to Wi-Fi or Ethernet?
- Does audio output work? Does microphone input work if present?
- Does shutdown complete normally?
- Does the first-session Redro Welcome dialog appear once after the desktop starts?
- Does the Papirus-Dark icon theme appear consistently in the panel, desktop, file manager, and applications menu?
- Does the Redro-branded wallpaper load in both the desktop and login greeter?
- Does the Start menu display the supplied Redro logo?
- Does Redro Wallpapers open the ten supplied Syrian province images, including Aleppo?
- Can a province image be selected through XFCE Desktop settings without a missing-file error?
- Does the **Install Redro OS** desktop shortcut open Calamares without asking for an unknown live-user password?
- Does the installer show Redro branding and the expected welcome page?
- Are language and keyboard pages usable?
- Does the partition page start with no disk action preselected?
- Does the summary clearly show the selected target and destructive operations?

For VM installation testing, take a VM snapshot first, use only its disposable virtual disk, and record whether installation completes, whether the VM boots from its virtual disk after detaching the ISO, whether LightDM appears, and whether the created user can log in. Do not attach or pass through a physical host disk.

## 5. Collect hardware information

Open the terminal and run:

    redro-hardware-scan

The report is read-only. It lists detected PCI, USB, storage, and network devices. Review it before sharing because device identifiers can be sensitive.

For more details, record the output of:

    uname -a
    lspci -nnk
    lsusb
    ip -brief link

Do not publish serial numbers, MAC addresses, or other personal identifiers.

## 6. Record results

Use docs/LIVE_TEST_REPORT.md and docs/HARDWARE_COMPATIBILITY.md. Record failures as well as successes, including the exact device model and firmware mode.

Keep the ISO filename, commit, and checksum with the report. If the screen goes black or the session fails, note the last visible message and hardware details rather than guessing at the cause.

## 7. Virtual-machine acceptance test

Run this test before attempting installation on physical hardware. Use a new VM with a disposable virtual disk and do not attach host disks or physical partitions.

Suggested baseline for the first pass:

- 2 virtual CPUs.
- 4 GB RAM.
- 40 GB dynamically allocated virtual disk.
- 128 MB virtual display memory where supported.
- Network adapter enabled with the hypervisor's default NAT mode.
- Test BIOS and UEFI as separate VM configurations; do not change firmware mode mid-install.

### VirtualBox

- Use a 64-bit Linux guest profile.
- Start with the default VMSVGA graphics controller.
- Leave 3D acceleration disabled for the first boot; test it separately only after the baseline works.
- After the live desktop appears, check that the pointer can move smoothly and that the display can be resized.
- Confirm the VirtualBox guest display integration starts in the XFCE session.
- If the guest service is active, inspect it with `systemctl status vboxservice`.

### QEMU/KVM and VMware

- For QEMU/KVM, check the guest agent and SPICE agent when those devices are configured: `systemctl status qemu-guest-agent spice-vdagentd`.
- Confirm the SPICE user agent starts in the XFCE session when SPICE display integration is enabled.
- For VMware, check the tools daemon: `systemctl status vmtoolsd`.
- Confirm the VMware user integration starts in the XFCE session when VMware Tools is available.
- A service being installed does not prove that the corresponding virtual device is exposed by the VM; record the hypervisor configuration and service state.

### Installer and account checks

1. Open Calamares and proceed to the user-creation page.
2. Create a test account with a non-empty password that meets the installer's policy.
3. Before confirming partition changes, verify that the target is the VM's disposable virtual disk and that no host disk is visible or selected.
4. Complete installation, shut down, detach the ISO, and boot from the VM disk.
5. Confirm that LightDM lists the created account and that the account can sign in with the password created during installation.
6. Reboot once more and confirm the installed system returns to the login screen.

Record each result as pass, fail, or not tested. A successful ISO build and boot-catalog check are not substitutes for these runtime checks.

## 8. Current development image reference

The development image produced by workflow run 150 was uploaded as the GitHub Actions artifact `redro-live-x86_64-150`. The artifact download is available from the workflow run page. The artifact metadata SHA-256 digest refers to the downloaded ZIP archive, not the ISO inside it; verify the ISO using the matching `.sha256` file included in the archive.

## Scope of this image

- Live desktop evaluation only.
- Calamares is included in the development build but has not yet passed a complete VM installation test.
- No certified physical-hardware installation compatibility.
- No promise of persistence across live-session reboot.
- No certified hardware compatibility.
- No stable-release or upgrade path.


## Redro desktop widgets

The live desktop ships separate Conky widgets for the clock, system overview, and calendar. The refreshed clock and system widgets use undecorated movable windows with an unanchored initial position. In XFCE, hold **Alt** and drag with the left mouse button to move a widget; hold **Alt** and drag with the right mouse button to resize it. The widgets show CPU, memory, root-disk usage, network throughput, uptime, CPU core count, and load. Temperature and battery information appear only when the guest or host exposes matching Linux hardware interfaces; virtual machines may report N/A.

The icon theme is intentionally awaiting the user's selection. Do not treat Papirus-Dark as the final approved Redro icon identity. The desktop wallpaper candidate is also awaiting selection from the reviewed GitHub sources.
