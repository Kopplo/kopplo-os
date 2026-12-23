// Public keys that signed packages are checked against. The private key exists only as a secret
// in the release workflow. To replace a key: add the new one here, release, then sign with it.
#pragma once
#ifdef KOPPLO_TEST_UPDATES
#include "test_key.h"
#endif
struct ReleaseKey { int id; const char *pem; };
static const ReleaseKey RELEASE_KEYS[] = {
    {1, "-----BEGIN PUBLIC KEY-----\n"
        "MFkwEwYHKoZIzj0CAQYIKoZIzj0DAQcDQgAEa/m+5m7MmdmKbrvveElKD2PTimhH\n"
        "PxhrO3OyWNxduIgRm/gmf05o0gNnaM1avjSfe6XWrEQy2O/X0R5IkHk5zg==\n"
        "-----END PUBLIC KEY-----\n"},                 // 2026-12-23
#ifdef KOPPLO_TEST_UPDATES
    {999, KOPPLO_TEST_KEY},                            // never in a release
#endif
};
