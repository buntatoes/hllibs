# hl_crypto

Cryptographic primitives for **H** (`hlc` `v0.3.3+`). Licensed under Apache-2.0.

## Modules (`src/`)

- `sha512` (`src/sha512.hln`): FIPS 180-4 SHA-512 (`hash`, `hash_bytes`, `hash_str`, and `@[nogc]` streaming `Sha512State`).
- `hmac` (`src/hmac.hln`): RFC 2104 / RFC 4231 `hmac_sha256`, `hmac_sha512`, `@[nogc]` `HmacSha256State`, and `constant_time_eq`.
- `hkdf` (`src/hkdf.hln`): RFC 5869 `hkdf_sha256_extract`, `hkdf_sha256_expand`, and `hkdf_sha256`.
- `blake3` (`src/blake3.hln`): BLAKE3 256-bit `hash`, `keyed_hash`, `derive_key`, and `@[nogc]` streaming `Blake3Hasher` (single-chunk and multi-chunk Merkle tree).
- `chacha20_poly1305` (`src/chacha20_poly1305.hln`): RFC 8439 ChaCha20, Poly1305 (`Poly1305State`), and ChaCha20-Poly1305 AEAD `seal` / `open` (combined and detached) with constant-time tag verification.
- `lib` (`src/lib.hln`): Top-level re-exports plus CSPRNG helpers (`random_bytes`, `random_key32`, `random_nonce12`) backed by `std/rand`.

## Usage

```h
import "hl_crypto" as crypto
import "hl_crypto/sha512" as sha512
import "hl_crypto/blake3" as blake3
import "hl_crypto/chacha20_poly1305" as aead

def example() -> Void
  digest = sha512.hash_str("abc")
  b3 = blake3.hash("abc".slice(0, 3))
  key = crypto.random_key32()
  nonce = crypto.random_nonce12()
  _ = digest
  _ = b3
  _ = key
  _ = nonce
end
```

## Testing

```sh
make test
```
