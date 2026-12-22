# Releases

1. Change `version.txt`, commit, and push a tag with the same number: `v0.2.0`.
2. GitHub Actions runs the tests, builds every board, makes the release and publishes the packages on GitHub Pages.

Pages must be on for the repository, with "GitHub Actions" as the source.

## Signing packages

Without a key, packages are published unsigned and the hub warns before installing them. To sign:

1. On your own computer: `openssl ecparam -name prime256v1 -genkey -noout -out kopplo-key.pem`
2. Save the content as the repository secret `KOPPLO_SIGNING_KEY`, and keep a copy somewhere safe and offline.
3. `openssl ec -in kopplo-key.pem -pubout` gives the public key. Put it in `main/keys.h` as number 1.

A hub only trusts keys that are in its firmware. If the private key is ever lost or leaked, add a new one with the next number and release a new firmware.
