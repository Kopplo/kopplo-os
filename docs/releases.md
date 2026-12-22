# Releases

1. Change `version.txt`, commit, and push a tag with the same number: `v0.2.0`.
2. GitHub Actions runs the tests, builds every board, and makes the release.

Packages do not wait for a release. When a change on `main` has passed its tests, they are published on the branch `packages`, and every hub's list shows them within a few minutes. The packages that existed when the firmware was built are inside it, for hubs without internet. Raise a package's `version` when you change it, or hubs will not see the update.

## Signing packages

Without a key, packages are published unsigned and the hub warns before installing them. To sign:

1. On your own computer: `openssl ecparam -name prime256v1 -genkey -noout -out kopplo-key.pem`
2. Save the content as the repository secret `KOPPLO_SIGNING_KEY`, and keep a copy somewhere safe and offline.
3. `openssl ec -in kopplo-key.pem -pubout` gives the public key. Put it in `main/keys.h` as number 1.

A hub only trusts keys that are in its firmware. If the private key is ever lost or leaked, add a new one with the next number and release a new firmware.
