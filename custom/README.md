# FMT Ground Control custom build

This directory contains the FMT branding and authentication layer for the
QGroundControl-based desktop application.

## V1.0.1 login

- Default account: `FMT`
- Default password: `1234`
- The password is represented in the executable only as a salted SHA-256
  digest; it is not stored in QSettings.
- “Remember account” stores only the account name.
- “Show password” changes only the field display mode.

The login overlay blocks access to Fly, Plan, settings, and first-run prompts
until authentication succeeds.

