# Redro OS — ISO Testing Guide

## Scope

This guide covers a disposable testing image only. It is not a stable release and it does not install Redro to a physical disk. The current live ISO has no completed graphical installer.

## Build a testing ISO

1. Push a change to `iso/**`, `native/host/**`, the ISO workflow, or the two branding assets on `work/iso-testing-readiness`. That branch has a path-filtered push trigger and starts a testing build automatically.
2. Open the repository's Actions tab and select **Redro ISO test build** to inspect the run.
3. If manual dispatch is available, choose the `work/iso-testing-readiness` branch and set `confirm_test_build` to `yes` only when intentionally requesting an additional build.
4. Wait for the `build-iso` job to finish successfully.
5. Download the `redro-testing-x86_64-*` artifact from that workflow run.
7. Extract the ISO and its `.sha256` sidecar.
8. From a trusted local shell, run `sha256sum --check redro-*.iso.sha256` in the directory containing the ISO.

The workflow builds the native Redro package from the selected branch, stages it in a temporary unsigned CI-only repository, builds the Archiso profile, validates the ISO file and BIOS/UEFI El Torito entries, then uploads an Actions artifact. It does not create or update a GitHub Release.

## Virtual machine first

Use a disposable VM before trying physical hardware:
- Architecture: x86_64.
- Memory: 4 GiB initially; later compare 2, 4, and 8 GiB.
- CPUs: 2.
- Display: standard VGA or virtio graphics.
- Network: NAT.
- Firmware: run separate UEFI and legacy BIOS tests.
- Boot the ISO in live mode only.
- Do not attach a real system disk and do not start an installation.

Check:
- Live user login and XFCE desktop startup.
- Nemo default file-manager behavior.
- Papirus-Dark icon rendering.
- Redro Control Center launch and basic pages.
- NetworkManager and PipeWire availability.
- Hardware scan output.
- Reboot and shutdown.

Record the workflow run URL, branch commit SHA, ISO filename, SHA-256, VM version, firmware mode, memory, CPU count, screenshots, and logs.

## Current limitations

- A graphical installer is not integrated. Installation tests are blocked.
- The CI-local Redro package repository is unsigned and exists only inside the disposable build job. It is not a production repository and must not be copied into installed systems.
- The native control center and live desktop still need runtime validation.
- The test ISO is not a stable or security-supported release.
- No driver installation, partitioning, or disk modification is performed by the hardware scanner.

## Failure reporting

If a build fails, retain the workflow run URL and failing step. If a VM boot fails, record the firmware mode, VM configuration, ISO SHA-256, and relevant boot logs. Do not mark the test as passed based only on artifact creation.