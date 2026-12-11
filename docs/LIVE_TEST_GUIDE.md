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

The desktop includes an **Install Redro OS** shortcut and an Applications-menu entry. Open it to verify that the Calamares wizard starts and displays Redro branding. Do not write to a real computer's disk yet. Complete an installation only inside a disposable VM with a throwaway virtual disk and no host-disk passthrough.

## 4. Check the desktop

- Does the display reach the XFCE desktop without a black screen or repeated restart?
- Do the mouse, keyboard, display resolution, and panel work?
- Does the applications menu open?
- Do the file manager and terminal open?
- Does the Redro Control Center launch from the applications menu?
- Does the application catalog populate and launch an application?
- Do the clock, calendar, and system-monitor widgets appear?
- Can the widgets be moved and closed?
- Do the Redro Dark/Light settings respond?
- Does the network indicator show the correct state?
- Can you connect to Wi-Fi or Ethernet?
- Does audio output work? Does microphone input work if present?
- Does shutdown complete normally?
- Does the **Install Redro OS** desktop shortcut open Calamares?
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

## Scope of this image

- Live desktop evaluation only.
- Calamares is included in the development build but has not yet passed a complete VM installation test.
- No certified physical-hardware installation compatibility.
- No promise of persistence across live-session reboot.
- No certified hardware compatibility.
- No stable-release or upgrade path.
