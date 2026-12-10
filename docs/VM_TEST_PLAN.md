# Redro OS Virtual Machine Test Plan

## Purpose

Virtual-machine testing is the primary validation gate before testing Redro OS on physical computers. CI can prove that packages and an ISO were produced; it cannot prove that the ISO boots, that the desktop works, or that an installation survives updates.

This plan is a test checklist, not a claim that any test has already passed.

## Current test image

- Latest workflow run: [GitHub Actions #77](https://github.com/mhamedshasho/Redro-OS/actions/runs/48643987905)
- Artifact: [Download redro-live-x86_64-iso](https://github.com/mhamedshasho/Redro-OS/actions/runs/48643987905/artifacts/16456401211)
- ISO filename: `redro-2026.12.10-x86_64.iso`
- ISO SHA-256: `17f5217e21d168e8532304fbff108cd7918431c6dea0ee0321e903bee0208864`
- Artifact archive size: 1,274,752,775 bytes (about 1.27 GB).
- Artifact archive SHA-256: `5433bb3bb6b2883a1689ee6790be0eedf461b12af380ddf2725bf7e3586fd399`

Verify the extracted ISO checksum before booting it. On Linux, run:

```bash
sha256sum redro-2026.12.10-x86_64.iso
```

The output must match the ISO SHA-256 value above.

This image has passed CI ISO creation, ISO 9660 format validation, BIOS and UEFI El Torito catalog checks, checksum generation, and artifact upload. It has not yet passed a VM boot test or physical hardware test.

### Previous VM failure (older artifact)

The earlier artifact's BIOS QEMU run reached the Arch Linux initramfs, but stopped at `initrd-switch-root.service` and entered emergency mode. The cause was a missing Archiso `mkinitcpio` hook configuration in the profile. The profile was subsequently updated; the new artifact still needs to be boot-tested to verify the fix.

## First VM configuration

Start with a conservative baseline so boot problems are easier to diagnose:

- VM type: Linux, Arch Linux (64-bit) or Other Linux (64-bit).
- Memory: 4096 MB.
- Processors: 2 virtual CPUs.
- Virtual disk: 30 GB, dynamically allocated; the live test does not install to it.
- Firmware: UEFI for the first run.
- Display: default virtual graphics adapter, with 128 MB video memory if configurable.
- Network: NAT.
- Optical drive: attach the extracted Redro ISO and boot from it.

Do not install to a real disk. The current image is a live evaluation environment and does not include a graphical installer.

## Test environments

After the first baseline run, repeat the relevant tests with:
- 2 GB RAM: low-memory behavior and zram pressure.
- 4 GB RAM: baseline usability.
- 8 GB RAM: normal desktop behavior and comparison.
- UEFI firmware; test legacy BIOS separately if the VM platform supports it.
- At least one clean virtual disk with enough space for future installation testing.

Record the VM application/version, virtual CPU count, RAM, disk size, firmware mode, ISO checksum, and test date for every run.

## Gate A — Live ISO boot

- [ ] ISO boots to the live desktop in UEFI mode.
- [ ] ISO boots in legacy BIOS mode, if supported.
- [ ] No fatal boot, display-manager, WebKit, or native-host errors.
- [ ] Automatic `redro` account setup completes before tty1 autologin.
- [ ] Live desktop runs as the unprivileged `redro` user, not root.
- [ ] Locked-password autologin works without exposing a password prompt.
- [ ] Redro desktop appears without requiring the user to type commands.
- [ ] Keyboard, pointer, window controls, launcher, and workspace controls respond.
- [ ] Arabic and English can be selected; RTL layout is correct.
- [ ] Network status is understandable when disconnected and connected.
- [ ] Reboot and shutdown controls behave safely.

## Gate B — Desktop and native bridge

- [ ] System status displays hostname, CPU, memory, and storage values without freezing.
- [ ] Status refresh does not create unbounded CPU or memory growth.
- [ ] Installed desktop applications are discovered from desktop entries.
- [ ] Launching an application by its catalog entry works.
- [ ] Missing or invalid applications produce a visible, recoverable error.
- [ ] The desktop remains usable if the native bridge is unavailable.
- [ ] No remote webpage or arbitrary command can be invoked through the bridge.

## Gate C — Memory and responsiveness

Run the same sequence at 2 GB, 4 GB, and 8 GB:
1. Boot and wait for the desktop to settle.
2. Record idle memory and swap/zram status.
3. Open the launcher and several windows.
4. Launch a browser and one lightweight native application if available.
5. Switch workspaces and change language/appearance.
6. Close applications and wait for memory to settle.

Record:
- Idle and peak RAM use.
- ZRAM size, used amount, and compression ratio.
- CPU load during compression pressure.
- UI responsiveness, stalls, and application failures.

Do not advertise a 2 GB compatibility guarantee until this gate passes repeatedly. ZRAM is compressed swap, not additional physical RAM.

## Gate D — Installed system

This gate remains blocked until an installer exists.

- [ ] Install to a disposable virtual disk using the graphical installer.
- [ ] Complete first boot with the ISO detached.
- [ ] Create or verify a normal non-root user session.
- [ ] Verify network, audio, graphics, storage, and desktop startup.
- [ ] Reboot several times and verify the installation remains usable.

## Gate E — In-place updates

This gate remains blocked until signed repositories, the graphical updater, and the privileged transaction service exist.

- [ ] Check for updates from the desktop UI.
- [ ] Review a transaction summary before approval.
- [ ] Download only required package metadata and archives.
- [ ] Apply updates without downloading or reinstalling the ISO.
- [ ] Reboot if requested and verify the system still starts.
- [ ] Confirm interrupted or failed transactions show a useful recovery message.
- [ ] Confirm package signatures and repository trust are enforced.

## Gate F — Desktop editions

This gate remains blocked until edition management exists.

- [ ] Install the LXQt edition from the graphical interface.
- [ ] Switch to LXQt without downloading another ISO.
- [ ] Reboot and confirm the selected desktop starts.
- [ ] Return to the Redro desktop without a fresh installation.
- [ ] Confirm edition changes do not remove essential system packages.

## Test report template

For each run, record:

| Field | Result |
|---|---|
| Date / tester | |
| VM platform and version | |
| ISO filename and SHA-256 | |
| RAM / vCPU / disk | |
| Firmware | |
| Live boot | Pass / Fail / Blocked |
| Desktop and bridge | Pass / Fail / Blocked |
| Memory behavior | Pass / Fail / Blocked |
| Installed boot | Pass / Fail / Blocked / Not implemented |
| In-place update | Pass / Fail / Blocked / Not implemented |
| LXQt switching | Pass / Fail / Blocked / Not implemented |
| Issues and logs | |

## Release criteria

A CI build is not a VM test result. A test is passed only when it has been run in a VM and its configuration and outcome are recorded. Do not call Redro OS stable, installer-ready, update-ready, or 2 GB compatible until the corresponding gates have passed.

## Automated QEMU smoke test

A manual GitHub Actions workflow is available at [VM boot smoke test](../.github/workflows/vm-boot-smoke.yml).

1. Open the repository's Actions tab.
2. Select **Redro VM boot attempt and desktop evidence** and choose **Run workflow**.
3. Enter the release build number (for example, `77`).
4. Wait for the BIOS and UEFI QEMU sessions to finish.
5. Download the `redro-vm-smoke-<build>` artifact and inspect both screenshots, OCR text files, QEMU logs, and the downloaded ISO checksum.

The workflow downloads the release ISO and its published SHA-256 sidecar, verifies the digest before booting, captures visual evidence after a timed boot attempt, and uses OCR to require visible Redro desktop text in both firmware modes. A passing OCR check is a useful smoke-test signal, not proof that every desktop control or hardware feature works. Review the screenshots and logs, then record the actual outcome in the test report above. This workflow does not install Redro OS to a disk.

