# hl_crypto

Cryptographic primitives for **H** (`hlc` `v0.4.0+`). Licensed under Apache-2.0.

## Modules (`src/`)

- `sha512` (`src/sha512.hln`): FIPS 180-4 SHA-384 and SHA-512 (`hash`, `hash_bytes`, `hash_str`, `sha384_hash`, `sha384_hash_bytes`, and `@[nogc]` streaming `Sha512State`).
- `sha3` (`src/sha3.hln`): FIPS 202 SHA3-256, SHA3-512, SHAKE128, SHAKE256, `keccak_f1600`, and streaming `KeccakState`.
- `hmac` (`src/hmac.hln`): RFC 2104 / RFC 4231 `hmac_sha256`, `hmac_sha512`, `@[nogc]` `HmacSha256State`, and `constant_time_eq`.
- `hkdf` (`src/hkdf.hln`): RFC 5869 `hkdf_sha256_extract`, `hkdf_sha256_expand`, and `hkdf_sha256`.
- `kdf` (`src/kdf.hln`): RFC 5869 `hkdf_sha512*` and RFC 8018 `pbkdf2_hmac_sha256` / `pbkdf2_hmac_sha512`.
- `argon2` (`src/argon2.hln`): RFC 9106 Argon2id (`argon2id_hash`, `argon2id_hash_with_ad`) with internal RFC 7693 BLAKE2b.
- `blake3` (`src/blake3.hln`): BLAKE3 256-bit `hash`, `keyed_hash`, `derive_key`, and `@[nogc]` streaming `Blake3Hasher` (single-chunk and multi-chunk Merkle tree).
- `chacha20_poly1305` (`src/chacha20_poly1305.hln`): RFC 8439 ChaCha20, Poly1305 (`Poly1305State`), ChaCha20-Poly1305 AEAD `seal` / `open` (combined and detached), and HChaCha20 / XChaCha20-Poly1305 (`xchacha20_seal` / `xchacha20_open`).
- `aes_gcm` (`src/aes_gcm.hln`): NIST SP 800-38D AES-128-GCM and AES-256-GCM AEAD (`aes128_gcm_seal` / `aes128_gcm_open`, `aes256_gcm_seal` / `aes256_gcm_open`, plus detached variants) with 12-byte nonces, 16-byte tags, and constant-time tag verification.
- `x25519` (`src/x25519.hln`): RFC 7748 constant-time X25519 key exchange (`x25519`, `x25519_public_key`, `x25519_shared_secret`, `x25519_keypair`, `X25519Keypair`).
- `ed25519` (`src/ed25519.hln`): RFC 8032 pure Ed25519 signatures (`ed25519_public_key`, `ed25519_keypair_from_seed`, `ed25519_keypair`, `ed25519_sign`, `ed25519_verify`, `Ed25519Keypair`).
- `lib` (`src/lib.hln`): Top-level re-exports plus CSPRNG helpers (`random_bytes`, `random_key32`, `random_nonce12`, `random_nonce24`) backed by `std/rand`.

## Usage

```h
import "hl_crypto" as crypto
import "hl_crypto/sha512" as sha512
import "hl_crypto/blake3" as blake3

def example() -> Void
  digest = sha512.hash_str("abc")
  b3 = blake3.hash("abc".slice(0, 3))
  key = crypto.random_key32()
  nonce = crypto.random_nonce12()
  kp = crypto.ed25519_keypair()
  _ = digest
  _ = b3
  _ = key
  _ = nonce
  _ = kp
end
```

## Testing

```sh
make test
```
