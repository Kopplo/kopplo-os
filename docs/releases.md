# Releases

1. Change `version.txt`, commit to `main`, and press "Run workflow" on the page [Actions, Release](https://github.com/Kopplo/kopplo-os/actions/workflows/release.yml). Pushing a tag with the same number, such as `v0.2.0`, does the same.
2. GitHub Actions runs the tests, builds every board, and makes the release.

Packages do not wait for a release. When a change on `main` has passed its tests, they are published on the branch `packages`, and every hub's list shows them within a few minutes. The packages that existed when the firmware was built are inside it, for hubs without internet. Raise a package's `version` when you change it, or hubs will not see the update.

## How a hub updates itself

The release puts the firmware on the branch `firmware`, with `<board>.txt` beside it: the version, the size and the SHA-256 of the file, signed. Every hub looks there now and then and shows a new version under Settings, Updates, next to those of the packages. The owner decides when; the hub never does this by itself.

- The new version is written to the half of the storage that is not in use. A lost connection goes on where it stopped, and after a power cut the hub is as it was.
- It is started only when the signature, the size, the SHA-256, the board and the version are right, and only when it is newer.
- It is on trial for two minutes, and has to find the network. If it crashes, is restarted or cannot be reached, the old version comes back and the hub says so.

The old version must therefore be able to read what the new one has saved: add to the files, do not change what is there. Try an update before the release with a key of your own: `python tools/build.py <board> -DKOPPLO_TEST_KEY=<public key> -DKOPPLO_TEST_PLACE=<https address of a folder, with / at the end>`.

## Signing

Without a key, packages are published unsigned and the hub warns before installing them, and the hubs are not offered new firmware at all. To sign:

1. On your own computer: `openssl ecparam -name prime256v1 -genkey -noout -out kopplo-key.pem`
2. Save the content as the repository secret `KOPPLO_SIGNING_KEY`, and keep a copy somewhere safe and offline.
3. `openssl ec -in kopplo-key.pem -pubout` gives the public key. Put it in `main/keys.h` as number 1.

A hub only trusts keys that are in its firmware. If the private key is ever lost or leaked, add a new one with the next number and release a new firmware.
