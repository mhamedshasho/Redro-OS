# Redro OS ISO QA report

## Test target

- Workflow: [Redro ISO test build](https://github.com/mhamedshasho/Redro-OS/actions/runs/48821743273)
- Branch: `work/iso-testing-readiness`
- Commit: `69dfb42fd84c035977af6a2fa987d221030c6da1`
- ISO: `redro-2026.12.11-x86_64.iso`
- SHA-256: `70a7f48db6ad2a0ca3b6e9b021883748647b6828a67af5ce652f906decdbbb32`
- VM evidence: [redro-vm-evidence-232](https://github.com/mhamedshasho/Redro-OS/actions/runs/48821743273/artifacts/16544247806)

## Results observed

| Check | Result | Evidence |
|---|---|---|
| Archiso build job | Passed | Workflow job `build-iso` completed successfully |
| ISO artifact download | Passed | VM job downloaded the artifact |
| SHA-256 verification | Passed | `sha256sum --check` returned OK |
| ISO BIOS/UEFI boot catalog | Passed | Build job's El Torito validation succeeded |
| Legacy BIOS VM visual check | Failed | Captured 720×400 screenshot was entirely black; Tesseract OCR output was empty |
| UEFI VM visual check | Not run | The BIOS step failed and the original workflow skipped the next step |

## BIOS failure details

The BIOS VM step launched QEMU with 4096 MiB RAM and 2 vCPUs, waited 70 seconds, captured a screenshot, and searched OCR output for a Redro/live-session label. The screenshot is black. The QEMU log only reports termination by the workflow timeout and an X-server shutdown message; it does not identify a guest kernel or bootloader error.

This evidence proves that the automated visual check did not observe a usable boot screen. It does not yet distinguish an ISO boot failure from a headless display/capture problem. Do not mark BIOS boot as passed.

## QA changes on agent branch

- The UEFI test step now runs even if the BIOS test fails, so both firmware paths can produce independent results.
- BIOS and UEFI OCR failures now print an explicit diagnostic and the corresponding QEMU log.
- The ISO profile README now describes the actual XFCE + native Qt 6 architecture rather than the obsolete Openbox/GTK/WebKit prototype.

## Remaining verification

- [ ] Re-run the testing workflow against the updated QA branch after review.
- [ ] Inspect both BIOS and UEFI screenshots and QEMU logs.
- [ ] If the screen remains black, add serial/kernel-console evidence or use a different QEMU display backend before changing the ISO boot configuration.
- [ ] Confirm XFCE login, Nemo, Papirus-Dark, Redro Control Center, network, audio, reboot, and shutdown interactively in a disposable VM.
- [ ] Keep physical-hardware testing blocked until VM boot is confirmed.
- [ ] Keep stable release publishing blocked pending owner approval.

A successful ISO build, checksum, or El Torito catalog check is not a substitute for a successful live-session boot.
