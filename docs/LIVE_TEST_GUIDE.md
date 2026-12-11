# Redro OS — first live test guide

This image is an experimental x86_64 live system for manual evaluation. It includes the Calamares graphical installer, but installation has not yet passed a complete virtual-machine acceptance test. Do not install it on a physical computer.

## 1. Get the released image

Release: [Redro OS 2026.1](https://github.com/mhamedshasho/Redro-OS/releases/tag/v2026.1)

Direct ISO: [redro-2026.1-x86_64.iso](https://github.com/mhamedshasho/Redro-OS/releases/download/v2026.1/redro-2026.1-x86_64.iso)

SHA-256:

```
407bd0805d25b192efff2593c1826bc54c9931df2c5ceb351b6122f873d5c686
```

On Linux, verify the downloaded ISO with:

    sha256sum redro-2026.1-x86_64.iso

Compare the printed digest with the value above. The release also includes a `.sha256` checksum file.

Build workflow: https://github.com/mhamedshasho/Redro-OS/actions/runs/48755978050

## 2. First test: use a disposable virtual machine

Do not write this image to a USB drive or install it on a physical computer for the first test. Use a new VM with a disposable virtual disk. Do not attach host disks or physical partitions.

Suggested baseline:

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
- After the live desktop appears, check pointer movement and display resizing.
- If the guest service is active, inspect it with `systemctl status vboxservice`.

### QEMU/KVM and VMware

- For QEMU/KVM, check the guest agent and SPICE agent when those devices are configured: `systemctl status qemu-guest-agent spice-vdagentd`.
- For VMware, check the tools daemon: `systemctl status vmtoolsd`.
- A service being installed does not prove that the corresponding virtual device is exposed by the VM; record the hypervisor configuration and service state.

## 3. Boot the live desktop

1. Attach the ISO to the VM's virtual optical drive.
2. Start the VM and select **Redro OS Live Desktop**.
3. Allow the live session to start.
4. Confirm that the XFCE desktop appears and remains responsive.

The current 2026.1 image uses quiet kernel boot parameters, but the requested custom Redro red progress-line Plymouth splash has not yet been implemented. Do not treat the current boot screen as the final visual design.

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

## 5. Installer and account acceptance test

1. Take a VM snapshot before starting installation.
2. Open Calamares and proceed to the user-creation page.
3. Create a test account with a non-empty password that meets the installer's policy.
4. Before confirming partition changes, verify that the target is the VM's disposable virtual disk and that no host disk is visible or selected.
5. Complete installation.
6. Shut down, detach the ISO, and boot from the VM disk.
7. Confirm that LightDM lists the created account and that the account can sign in with the password created during installation.
8. Reboot once more and confirm that the installed system returns to the login screen.

Record whether the last-used account is automatically selected separately from whether the account list is displayed. The latter is configured; last-used-account selection has not yet been runtime-verified.

## 6. Check package updates

Only after a successful VM installation and first login:

    pacman -Q redro-os
    sudo pacman -Syu

The package repository is currently a testing channel. Repository/package signatures and a graphical updater/rollback are not yet implemented. Record any package-manager error exactly; do not force package replacement or bypass signature checks.

## 7. Collect hardware information

Open a terminal and run:

    redro-hardware-scan

The report is read-only. It lists detected PCI, USB, storage, and network devices. Review it before sharing because device identifiers can be sensitive.

For more details, record:

    uname -a
    lspci -nnk
    lsusb
    ip -brief link

Do not publish serial numbers, MAC addresses, or other personal identifiers.

## 8. Record results

Use `docs/LIVE_TEST_REPORT.md` and `docs/HARDWARE_COMPATIBILITY.md`. Record failures as well as successes, including the exact hypervisor, VM configuration, firmware mode, and ISO checksum.

Record each test as pass, fail, or not tested. A successful ISO build and boot-catalog check are not substitutes for runtime checks.

## Current acceptance status

- ISO build and ISO boot-catalog validation: passed in CI.
- Calamares and Redro theme presence in the final SquashFS: passed in CI.
- Native desktop build and CTest suite: passed in CI.
- Live boot in a VM: not yet verified.
- Calamares installation in a VM: not yet verified.
- Installed-system first boot and account login: not yet verified.
- Package update on an installed VM: not yet verified.
- Physical hardware compatibility: not certified.

A successful build is not proof that the installer works or that installation is safe.
