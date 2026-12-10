# Redro OS Virtual Machine Test Plan

## Purpose

Virtual-machine testing is the primary validation gate before testing Redro OS on physical computers. CI can prove that packages and an ISO were produced; it cannot prove that the ISO boots, that the desktop works, or that an installation survives updates.

This plan is a test checklist, not a claim that any test has already passed.

## Current test image

- Latest workflow run: [GitHub Actions #48631750764](https://github.com/mhamedshasho/Redro-OS/actions/runs/48631750764)
- Artifact: [Download redro-live-x86_64-iso](https://github.com/mhamedshasho/Redro-OS/actions/runs/48631750764/artifacts/16450336182)
- ISO filename: `redro-2026.12.10-x86_64.iso`
- ISO SHA-256: `f9fb083868c587c412bc63f851bf729377d928b7626b0245e929cf6bd457eca5`
- Artifact archive size: 1,219,282,779 bytes (about 1.22 GB).
- Artifact archive SHA-256: `1f81915e0f1b9685a6693882892adbc520e8688e183c38ec6a1e885b91f74602`

Verify the extracted ISO checksum before booting it. On Linux, run:

```bash
sha256sum redro-2026.12.10-x86_64.iso
```

The output must match the ISO SHA-256 value above.

The previous QEMU attempt documented below applies to the older artifact from run #44. This newer artifact was built after the Archiso hook configuration was added. It has passed CI image creation and checksum validation, but it has not yet passed a VM boot test.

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
