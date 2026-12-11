# Redro OS — Signed Repository Operations

## Status

Design and release procedure only. Redro does not yet operate a production signed binary repository. Do not publish a repository URL, signing fingerprint, package availability claim, or stable security claim until the release gates below are completed.

## Trust model

Redro uses the Arch Linux pacman/libalpm trust model. The host package manager verifies repository database signatures and package signatures according to the configured SigLevel policy. Redro must not implement a parallel signature verifier for pacman packages.

Trust is split into distinct authorities:
- Upstream Arch Linux keyring and official repositories.
- Redro package-signing key and Redro repository.
- Optional third-party sources such as Flatpak remotes, Snap, AUR, and publisher-managed AppImages.

A trusted Arch package does not automatically make a third-party application trusted. A successful update from one source does not establish that all other sources were checked.

## Key custody

- Generate the production Redro signing key on a controlled offline signing workstation.
- Keep the private signing key off GitHub, source repositories, build runners, ISO images, and user machines.
- Never commit private keys, exported secret-key files, passphrases, or signing tokens.
- Keep encrypted offline backups under separate access control.
- Record the public key fingerprint through an independently verifiable project channel.
- Require at least two-person review for key custody changes and production key rotation.
- Document key creation date, algorithm, fingerprint, purpose, custody owner, backup status, and revocation procedure.
- Use a separate short-lived or isolated test key for CI and disposable test repositories. It must never be trusted by production clients.

## Client bootstrap

A fresh installation must already trust the Redro package key before it can securely install the package that configures that trust.

The initial trust anchor must therefore be delivered through the reviewed installation image or a separately authenticated installation process. A future redro-keyring package can rotate and extend trust only after the initial key is trusted.

Never bootstrap trust by downloading a public key from the same untrusted mirror and accepting it without fingerprint verification.

## Repository publication

1. Build packages in a clean, pinned Arch build environment.
2. Record source commit, package version, architecture, build environment, dependency metadata, and artifact SHA-256.
3. Review package contents and install/remove scripts.
4. Sign each package with the production Redro package key in the controlled signing environment.
5. Generate repository database and file database from the reviewed package set.
6. Sign repository database metadata.
7. Verify package and database signatures from a clean client configured with the Redro keyring.
8. Publish immutable package artifacts before publishing repository metadata that references them.
9. Publish the signed database last so clients never see metadata referring to missing artifacts.
10. Retain prior package versions for recovery and reproducibility investigations.
11. Record the publication event, source commit, artifact checksums, signer fingerprint, and verification result.

Do not overwrite a package filename with different bytes. Use unique package versions and immutable artifact paths.

## Client repository policy

- Configure a dedicated Redro repository with an explicit SigLevel requiring trusted package and database signatures.
- Do not use TrustAll, Never, or a global signature-policy downgrade to make repository setup work.
- Do not add a Redro mirror based on unverified redirects or user-controlled URL input.
- Keep Arch and Redro repository definitions separate and reviewable.
- Treat repository priority and package replacement rules as security-sensitive configuration.
- Do not silently replace upstream packages with Redro builds.
- If repository metadata is missing, expired, malformed, or has an invalid signature, stop that source's transaction and show a clear error.
- Do not describe a failed signature check as a network problem or silently retry with weaker verification.

## Key rotation and revocation

A planned rotation requires an overlap period in which existing trusted clients can authenticate the new public key using the old trusted key. The keyring update must be signed by the currently trusted authority.

For suspected private-key compromise:
1. Stop repository publication using the affected key.
2. Publish a security advisory through an independent project channel.
3. Prepare a replacement key using the offline custody process.
4. Distribute a revocation and replacement trust update through a channel clients can authenticate.
5. Re-sign repository metadata and packages as required.
6. Test recovery from an installation that trusts only the compromised key.
7. Document client remediation steps and affected package versions.

Do not claim immediate revocation is possible for offline machines. A client cannot learn about a revocation until it receives an authenticated update.

## Release metadata and changelog integrity

The user-facing changelog must be generated from reviewed release metadata tied to actual package changes. It is descriptive, not a substitute for package signatures.

Each release record should include:
- Stable release identifier and publication timestamp.
- Affected package names and versions.
- Change category: security, system, desktop, application, driver/firmware, or compatibility.
- Human-readable summary and concrete change list.
- Download size and required free disk space when measured.
- Reboot or logout requirement and reason.
- Known compatibility notes.
- Source commit and release artifact references.
- Security advisory identifier when applicable.

The updater must distinguish release notes, exact transaction preview, and verification status. Never invent release notes from a planned feature or an unmerged commit.

## Failure behavior

The update UI must fail closed for the affected source when repository signature verification fails, the configured key is unknown or revoked, metadata is malformed or references unavailable artifacts, dependency conflicts occur, another package transaction holds the lock, disk-space preflight fails, or the transaction exits unsuccessfully or is interrupted.

Preserve package-manager exit status and useful logs. Do not claim that a transaction succeeded merely because the UI process launched or the download completed.

## Production acceptance checklist

- [ ] Production signing key generated and fingerprint independently published.
- [ ] Private key absent from repository, Actions artifacts, build logs, and ISO.
- [ ] Initial key trust securely bootstrapped on a clean installation.
- [ ] Signed redro-keyring package built and tested.
- [ ] Signed repository database and package artifacts verified on a clean client.
- [ ] Client repository uses strict signature policy.
- [ ] Invalid signature and unknown-key tests fail closed.
- [ ] Key rotation tested with old and new client installations.
- [ ] Compromised-key recovery procedure exercised in a disposable VM.
- [ ] Mirror outage, missing artifact, malformed metadata, and stale metadata tested.
- [ ] Prior package versions and publication records retained.
- [ ] User-facing update status distinguishes checked, failed, skipped, and unavailable sources.
- [ ] Project owner approves production repository launch.

## Explicit non-goals

- No custom package manager replacing pacman/libalpm.
- No global signature bypass.
- No private signing key in GitHub Actions.
- No automatic installation of third-party package managers or remotes.
- No claim that AUR build recipes are equivalent to signed official binary packages.
- No promise of automatic rollback on filesystems without a tested snapshot mechanism.