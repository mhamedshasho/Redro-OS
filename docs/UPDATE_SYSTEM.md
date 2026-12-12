# Redro OS Software Update Center

## Current user-facing behavior

The native Redro Control Center has a dedicated **Software Updates** page.

1. On opening the page, Redro runs `checkupdates` from `pacman-contrib` in a non-blocking Qt process.
2. The page lists package names and available `installed → candidate` version changes from the configured Arch repositories.
3. It reports the number of available updates, the last check time, or that the system is up to date.
4. The user explicitly selects **Install all updates** and confirms.
5. Redro opens KDE Plasma Terminal and runs `sudo pacman -Syu`. Pacman displays the transaction, authorization prompt, download/install progress, and errors.

The same page can be refreshed manually. Checks have a two-minute timeout, keep the Control Center responsive, and refuse to start while a pacman lock or an unready root filesystem is detected. The update center is not supposed to claim that updates were installed merely because the terminal opened.

## Current limitations

This is a functional first iteration, not full Linux Mint Update Manager parity:
- Transaction summary and package selection are shown by pacman in the terminal, not rendered inside Redro.
- The graphical check currently depends on `checkupdates`; repository/network failures are reported as check errors rather than as “up to date”.
- No signed Redro production repository is published yet.
- No Redro release changelog, update history, background refresh scheduler, rollback UI, or dedicated privileged service.
- Update detection depends on network access and valid configured repositories.
- The Control Center does not yet verify or promote Redro release channels.

## Planned next implementation

- Add a dedicated update service using libalpm/pacman APIs.
- Display package categories, installed/current versions, candidate versions, download size, and changelogs.
- Present a full transaction preview, including dependencies and removals, before approval.
- Use a narrowly scoped polkit-authorized helper for transactions.
- Add signed Redro package repositories and staged stable/testing channels.
- Record update history and clearly report interrupted or failed transactions.

## Security requirements

- Verify repository database and package signatures.
- Do not use TrustAll for production repositories.
- Serialize transactions and detect active package-manager locks.
- Require explicit approval before package changes.
- Never pass arbitrary shell commands from the UI to a privileged helper.
- Report failure accurately; never equate launching pacman with successful installation.

## Acceptance criteria

- Update list accurately reflects repository state.
- Empty update list shows a clear up-to-date state.
- Repository/network errors are distinguished from no updates.
- User approves before package installation.
- Pacman transaction outcome is visible to the user.
- Redro-owned packages update independently of ISO rebuilds once signed repository publishing is operational.
