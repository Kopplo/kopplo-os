// Public keys that signed packages are checked against. The private key exists only as a secret
// in the release workflow. To replace a key: add the new one here, release, then sign with it.
#pragma once
#ifdef KOPPLO_TEST_UPDATES
#include "test_key.h"
#endif
struct ReleaseKey { int id; const char *pem; };
static const ReleaseKey RELEASE_KEYS[] = {
    {1, nullptr},   // set when the first release key has been made, see docs/releases.md
#ifdef KOPPLO_TEST_UPDATES
    {999, KOPPLO_TEST_KEY},                            // never in a release
#endif
};
