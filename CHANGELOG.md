# Changelog

## 0.3.0

### Libraries Updated
- `hlwin`: Added `MouseButton` (left, right, middle) down/pressed/released tracking, `mouse_dx`/`mouse_dy` motion deltas, horizontal `scroll_x`, pointer focus (`mouse_inside`), `ctrl_down`/`alt_down` modifiers, `f11_pressed`, `wl_display.error` decoding, sequential `wp_fractional_scale_manager_v1` ID allocation, and cross-compositor fullscreen APIs (`window_open_mode`, `window_set_fullscreen`, `window_is_fullscreen` for Wayland and X11 `_NET_WM_STATE_FULLSCREEN`) (`src/events.hln`, `src/wayland.hln`, `src/x11.hln`, `src/window.hln`, `tests/hlwin_test.hln`, `man/man3/hlwin.3`).

## 0.2.0

### New Packages
- `hl_audio`: `@[nogc]` sample conversions, linear resampler, WAV codec, lock-free SPSC audio ring buffer, multi-voice mixer, and dynamic ALSA/PulseAudio/PipeWire/WASAPI/winmm sink backends.
- `hl_ecs`: Generational entity allocator, sparse-set component stores, tag sets, resource registry, deferred `CommandBuffer`, and multi-store intersection queries.
- `hl_gamepad`: Linux `evdev` and Windows `XInput` gamepad backends, unified `GamepadManager`, radial/axial deadzones, button edge tracking, and virtual testing backend.
- `hl_markdown`: CommonMark and GFM parser (ATX/Setext headings, fenced/indented code blocks, lists, task items, pipe tables, blockquotes, links/images, emphasis) with HTML and plain-text renderers.
- `hl_physics`: `@[nogc]` 2D/3D collision shapes, AABB/OBB SAT, raycasts, dynamic AABB BVH broadphase, and rigid-body simulation worlds.
- `hl_wire`: MessagePack, CBOR (RFC 8949), and Protobuf binary wire encoders/decoders with dynamic `WireVal` tree and IEEE-754 half-float helpers.
- `hl_xml`: Streaming lexer with line/column tracking, strict well-formedness validation, XML DOM tree, attribute/child navigation, entity escaping, and serializer.

### Libraries Deepened
- `hl_zip`: Added pure-H `LZ4` block/frame codec (`xxh32`) and `Zstandard` RFC 8878 frame codec (`xxh64`, Huffman literals, FSE/predefined sequences) alongside CLI `--format <hlz|lz4|zstd>` and magic auto-detection (`HLZ1` stays parallel per block; `LZ4`/`Zstd` run single-threaded per frame without external `DictID` dictionaries).
- `hl_crypto`: Added SHA-384, Keccak-f[1600] (`sha3_256`, `sha3_512`, `shake128`, `shake256`), HKDF-SHA512, PBKDF2-HMAC-SHA256 and PBKDF2-HMAC-SHA512, HChaCha20 and XChaCha20-Poly1305 (`random_nonce24`), and constant-time X25519 key exchange.
- `hl_sqlite`: Added `open_memory`, `open_readonly`, `busy_timeout`, `errcode`/`extended_errcode`, `autocommit`, `is_readonly`, `enable_foreign_keys`, `journal_mode`/`enable_wal`, savepoints, `transaction`/`with_transaction`, `backup_to`, single-cell query helpers, named parameter binding (`bind_*_named`), boolean helpers, `col_*_opt`, and `col_decltype`.
- `hl_ws`: Added client-side `wss://` TLS support via `std/tls`, `Sec-WebSocket-Protocol` negotiation, custom upgrade headers, strict RFC 6455 UTF-8 and close-code validation, `recv_message` auto-pong handling, and `close_handshake` (server `accept_conn*` remains plain `TcpStream` because `std/tls` is client-only).
- `hl_pool`: Added counting `Semaphore`, countdown `Latch`, bounded MPMC `Channel[T]`, `Future[T]` / `submit_future`, `parallel_map`, and `parallel_reduce`.
- `hl_datetime`: Added comparison operators across date/time/duration types, `Duration` arithmetic, calendar month/year arithmetic, `parse_date`, `parse_time`, exact ISO 8601 duration codec, and RFC 9110 HTTP-date parsing (IMF-fixdate, RFC 850, asctime).
- `hl_cli`: Added counted flags (`-vvv`), repeatable `multi_opt`, `f64_opt`, `choice_opt` / `.with_choices`, option aliases, hidden options, rest positionals, edit-distance suggestions for unknown options and subcommands, and bash/zsh/fish completion generation.
- `hl_linalg`: Added `Mat3`, `mat3_normal_matrix`, `Quat` Euler/matrix/look-rotation helpers, `mat4_compose`/`mat4_decompose`, `Vec3` `refract`/`project`/`reject`/`angle_to`, `Ray`, `Plane`, `Sphere`, `Frustum` (`from_view_proj`, `from_view_proj_vk`), and slab AABB / Möller-Trumbore triangle intersections.
- `hl_yaml`: Added document-scoped `&anchor` / `*alias` references, `<<:` merge keys, multi-document streams (`parse_all`, `stringify_all`), `get_path*` lookup queries, and `map_has`/`map_keys`/`map_set` (explicit `!` tags remain unsupported).
- `hl_image`: Added horizontal/vertical flips, 90/180/270 rotations, straight-alpha `blend_over`, `adjust_brightness`, `convolve_3x3`, `gaussian_blur_3x3`, `sharpen_3x3`, and uncompressed 24-bit/32-bit BMP encode/decode.

### Fixes
- `hlwin`: Moved `WlWindow.recv_buf` off the inline struct onto a lazily freed buffer to prevent an LLVM `-O1`/`-O2` hang on 16 KiB aggregate copies.
- `hl_ecs`: Rejected stale entity generations on sparse-set overwrite (preserving `0xFFFFFFFF -> 1` wrap-around) and cleared `@spawned` inside `CommandBuffer.clear()`.
- `hl_audio`: Fixed `(&hdr.dw_flags).volatile_load()` intrinsic syntax in the Windows `winmm` sink backend.
