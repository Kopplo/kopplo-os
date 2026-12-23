// The parts of kopplo::Crypto that OpenSSL does on a computer. Used by the tests and the simulator.
#pragma once
#include <openssl/evp.h>
#include <string>

inline std::string openssl_x25519(const std::string &secret, const std::string &other) {
  EVP_PKEY *mine = EVP_PKEY_new_raw_private_key(EVP_PKEY_X25519, nullptr, (const uint8_t *) secret.data(), 32);
  std::string out(32, '\0');
  size_t n = 32;
  bool ok = mine;
  if (other.empty()) {
    ok = ok && EVP_PKEY_get_raw_public_key(mine, (uint8_t *) &out[0], &n) == 1;
  } else {
    EVP_PKEY *theirs = EVP_PKEY_new_raw_public_key(EVP_PKEY_X25519, nullptr, (const uint8_t *) other.data(), 32);
    EVP_PKEY_CTX *c = ok ? EVP_PKEY_CTX_new(mine, nullptr) : nullptr;
    ok = c && theirs && EVP_PKEY_derive_init(c) == 1 && EVP_PKEY_derive_set_peer(c, theirs) == 1 && EVP_PKEY_derive(c, (uint8_t *) &out[0], &n) == 1;
    EVP_PKEY_CTX_free(c);
    EVP_PKEY_free(theirs);
  }
  EVP_PKEY_free(mine);
  return ok ? out : "";
}

inline bool openssl_chacha(bool seal, const std::string &key, uint64_t nonce, const std::string &also, std::string &text) {
  uint8_t iv[12] = {}, none[1];
  for (int i = 0; i < 8; i++) iv[4 + i] = (uint8_t) (nonce >> (8 * i));
  if (!seal && text.size() < 16) return false;
  const size_t size = seal ? text.size() : text.size() - 16;
  std::string tag = seal ? std::string(16, '\0') : text.substr(size);
  text.resize(size);
  auto *p = size ? (uint8_t *) &text[0] : none;
  EVP_CIPHER_CTX *c = EVP_CIPHER_CTX_new();
  int n;
  bool ok = EVP_CipherInit_ex(c, EVP_chacha20_poly1305(), nullptr, (const uint8_t *) key.data(), iv, seal) == 1 &&
            (seal || EVP_CIPHER_CTX_ctrl(c, EVP_CTRL_AEAD_SET_TAG, 16, &tag[0]) == 1) &&
            (also.empty() || EVP_CipherUpdate(c, nullptr, &n, (const uint8_t *) also.data(), (int) also.size()) == 1) &&
            (!size || EVP_CipherUpdate(c, p, &n, p, (int) size) == 1) && EVP_CipherFinal_ex(c, none, &n) == 1 &&
            (!seal || EVP_CIPHER_CTX_ctrl(c, EVP_CTRL_AEAD_GET_TAG, 16, &tag[0]) == 1);
  EVP_CIPHER_CTX_free(c);
  if (seal) text += tag;
  return ok;
}
