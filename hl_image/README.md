# hl_image

A pure-H RGBA8 image processing and codec library.

`hl_image` provides an `Image` container (`width: U32`, `height: U32`, `pixels: Array[U8]` RGBA8), geometric transforms, filters, alpha operations, and pure-H codecs for PPM, QOI, PNG, BMP, TGA, and Baseline JPEG.

## Transforms & Filters

- **Geometry**: `crop`, `flip_h`, `flip_v`, `rotate_90_cw`, `rotate_180`, `rotate_270_cw`.
- **Resampling**: `resize_nearest`, `resize_bilinear`, `resize_bicubic` (Catmull-Rom), plus parallel `_parallel` variants.
- **Color & Alpha**: `grayscale`, `invert`, `adjust_brightness`, `blend_over`, `premultiply_alpha`, `unpremultiply_alpha`.
- **Filtering**: `box_blur` (plus `box_blur_parallel`), `convolve_3x3`, `gaussian_blur_3x3`, `sharpen_3x3`.

## Formats

- **PPM (`hl_image/ppm`)**: Binary `P6` RGB decode and encode (8-bit and 16-bit maxval on decode, 8-bit on encode; ASCII `P3` is not supported).
- **QOI (`hl_image/qoi`)**: QOI specification RGB/RGBA decode and encode (`OP_RGB`, `OP_RGBA`, `OP_INDEX`, `OP_DIFF`, `OP_LUMA`, `OP_RUN`, and 8-byte end marker validation).
- **PNG (`hl_image/png`)**: Pure-H PNG decode and encode built on `std/compress/flate`, `std/hash/crc32`, and `std/hash/adler32`. Decode supports color types `0, 2, 3, 4, 6`, bit depths 8 and 16 (downsampled to RGBA8; indexed is 8-bit only), all 5 scanline filters (`None`/`Sub`/`Up`/`Avg`/`Paeth`), non-interlaced and Adam7 interlaced images, `tRNS` transparency, and per-chunk CRC-32 verification (1/2/4-bit PNGs are not supported). Encode writes 8-bit RGBA PNGs.
- **BMP (`hl_image/bmp`)**: Uncompressed 24-bit BGR and 32-bit BGRA decode and encode (top-down and bottom-up, including 32-bit `BI_BITFIELDS` decode).
- **TGA (`hl_image/tga`)**: Truevision TGA 24-bit BGR and 32-bit BGRA uncompressed encode/decode plus RLE (type 10) decode, with top-left, bottom-left, and right-to-left origin handling.
- **JPEG (`hl_image/jpeg`)**: Baseline DCT (`SOF0`) decode and encode supporting 1-component grayscale and 3-component YCbCr (4:4:4, 4:2:2, 4:2:0, and general MCU subsampling), 8-bit and 16-bit DQT, DHT, DRI/RST restart intervals, and APP/COM marker skipping. Progressive (`SOF2`) and arithmetic-coded JPEGs are not supported.

## Testing

```sh
make test
```

## License

Apache-2.0 — see [LICENSE](LICENSE).
