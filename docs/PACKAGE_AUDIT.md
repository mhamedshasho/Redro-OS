# Redro OS — Package CI Source-Ref Audit

**Review date:** 2026-12-11  
**Scope:** Arch package workflow and native package recipe.  
**Review type:** Static source review. No clean Arch dependency resolution or package build is claimed by this document.

## Finding: branch builds could compile main

The package workflow checks out the triggering commit, but the PKGBUILD's Git source URL previously cloned the repository's default branch without a branch selector. A workflow run from a feature branch could therefore compile source from main while appearing to validate the feature branch.

## Correction

The PKGBUILD now derives its source branch from REDRO_BUILD_REF and defaults to main only when no override is supplied. The package workflow supplies github.head_ref for pull requests and github.ref_name for branch pushes, then forwards that value explicitly into the unprivileged makepkg process.

This binds the package source checkout to the branch that triggered the workflow. It does not by itself prove the resulting package contains the expected code; the workflow must pass and the artifact/source commit must be checked.

## Current package workflow behavior

- Checks out the triggering GitHub ref.
- Installs Arch build dependencies in an Arch Linux container.
- Builds the package as an unprivileged user.
- Uploads the resulting package as an Actions artifact.
- Does not publish a production repository or GitHub Release.

## Required verification

- [ ] Run the package workflow on this branch.
- [ ] Run the package workflow from a pull request and confirm the head branch is selected.
- [ ] Inspect makepkg output to confirm the expected source branch/commit was checked out.
- [ ] Verify the resulting package version and contents.
- [ ] Keep package CI and ISO CI separate from stable-release approval.

## Limitations

This is a source-selection correction, not a package dependency audit or proof of a successful package build. Dependency resolution, package installation, ISO boot, runtime behavior, and physical hardware remain separate tests.
