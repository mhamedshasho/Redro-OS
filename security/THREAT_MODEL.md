# Redro OS Security Notes

## Trust boundary

HTML, CSS, JavaScript, installed web apps, and imported app folders are untrusted. They must not receive unrestricted host access.

## Required controls

- No arbitrary shell execution from desktop UI.
- No root privileges in the desktop process.
- Allowlisted native bridge methods only.
- Validate input types, paths, and operation arguments.
- Require confirmation for destructive or security-sensitive actions.
- Scope file access to user-selected locations.
- Keep credentials out of frontend source and logs.
- Treat downloaded app bundles as untrusted until validated.

## Before implementation

The bridge protocol, process ownership, permission model, and update mechanism must be reviewed before connecting the UI to real system operations.
