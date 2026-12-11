# Redro OS — Signed Repository Operations

## Status

Design and release procedure only. Redro does not yet have a production signed binary repository. Do not publish a repository URL, signing fingerprint, package availability claim, or stable security claim until the release gates below are completed.

## Trust model

Use the native Arch Linux pacman/libalpm trust model. Pacman must verify repository database and package signatures according to an explicit SigLevel policy. Do not build a parallel signature verifier for pacman packages.

Keep trust authorities separate:
- Upstream Arch Linux keyring and official repositories.
- Redro package-signing key and Redro repository.
- Optional third-party sources such as Flatpak, Snap, AUR, and publisher-managed AppImages.

A trusted Arch package does not automatically make a third-party application trusted.

## Key custody

- Generate the production Redro signing key on a controlled offline signing workstation.
- Keep the private key off GitHub, source repositories, build runners, ISO images, and user machines.
- Never commit private keys, exported secret-key files, passphrases, or signing tokens.
- Keep encrypted offline backups under separate access control.
- Publish the public-key fingerprint through an independently verifiable project channel.
- Record key creation date, algorithm, fingerprint, purpose, custody owner, backup status, and revocation procedure.
- Use a separate test key for CI and disposable test repositories; never trust it on production clients.

## Client bootstrap

A fresh installation must trust the Redro package key before it can securely install the package that configures that trust. Deliver the initial trust anchor through a reviewed installation image or another independently authenticated process.

Never bootstrap trust by downloading a public key from the same untrusted mirror and accepting it without fingerprint verification.

## Repository publication procedure

1. Build packages in a clean, pinned Arch build environment.
2. Record source commit, package version, architecture, build environment, dependency metadata, and artifact SHA-256.
3. Review package contents and install/remove scripts.
4. Sign reviewed packages in the controlled signing environment.
5. Generate repository database and file database from the reviewed package set.
6. Sign repository database metadata.
7. Verify package and database signatures from a clean client configured with the Redro keyring.
8. Publish immutable package artifacts before metadata that references them.
9. Publish signed repository metadata last.
10. Retain prior package versions for recovery and reproducibility investigations.
11. Record publication event, source commit, checksums, signer fingerprint, and verification result.

Do not overwrite a package filename with different bytes. Use unique package versions and immutable artifact paths.

## Client repository policy

- Configure a dedicated Redro repository with an explicit policy requiring trusted package and database signatures.
- Do not use TrustAll, Never, or a global signature-policy downgrade to make repository setup work.
- Keep Arch and Redro repository definitions separate and reviewable.
- Treat repository priority and package replacement rules as security-sensitive.
- Do not silently replace upstream packages with Redro builds.
- If metadata is missing, malformed, expired, or has an invalid signature, stop that source's transaction and show a clear error.
- Never describe a signature failure as a network problem or silently retry with weaker verification.

## Key rotation and compromise

For planned rotation, use an overlap period in which existing clients authenticate the new public key using the old trusted key. The keyring update must be signed by the currently trusted authority.

For suspected private-key compromise:
1. Stop publication using the affected key.
2. Publish an advisory through an independent project channel.
3. Prepare a replacement key using the offline custody process.
4. Distribute revocation and replacement trust updates through an authenticated channel.
5. Re-sign repository metadata and packages as required.
6. Test remediation from an installation that trusts only the compromised key.
7. Document client recovery steps.

## Release gates

- [ ] Production key generated and custody documented.
- [ ] Public fingerprint independently published.
- [ ] Keyring bootstrap tested from a clean installation.
- [ ] Packages and repository metadata are signed.
- [ ] Clean-client signature verification passes.
- [ ] Invalid signatures fail closed.
- [ ] Key rotation and revocation procedures are tested.
- [ ] Previous package versions are retained for recovery.
- [ ] Project owner approves production repository activation.

Until all gates pass, repository signing and secure Redro package delivery remain planned work.
