# hl_image

A pure-H RGBA8 image processing and codec library.

`hl_image` provides an `Image` container (`width: U32`, `height: U32`, `pixels: Array[U8]` RGBA8), geometric transforms (`crop`, `resize_nearest`, `resize_bilinear`), and pure-H encoders/decoders for PPM (`P6`), QOI, and PNG.

## Formats

- **PPM (`hl_image/ppm`)**: Binary `P6` RGB decode and encode (supports 8-bit and 16-bit maxval on decode).
- **QOI (`hl_image/qoi`)**: Full QOI specification RGB/RGBA decode and encode (`OP_RGB`, `OP_RGBA`, `OP_INDEX`, `OP_DIFF`, `OP_LUMA`, `OP_RUN`, and 8-byte end marker validation).
- **PNG (`hl_image/png`)**: Pure-H PNG decode and encode built on `std/compress/flate`, `std/hash/crc32`, and `std/hash/adler32` (RFC 1950 zlib framing, color types `0, 2, 3, 4, 6` at bit depth 8, all 5 scanline filters `None`/`Sub`/`Up`/`Avg`/`Paeth`, and per-chunk CRC-32 verification).

## Testing

```sh
make test
```

## License

Apache-2.0 — see [LICENSE](LICENSE).
