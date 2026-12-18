# Changelog

## 0.5.0

### New Packages
- `hl_nogc_io`: Added `@[nogc]` and `--no-gc` file I/O (`NogcFile`, `read_file_arena`, `read_file_heap`, `SliceLineReader`), cross-platform IPv4 sockets (`NogcTcpListener`, `NogcTcpStream`, `NogcUdpSocket`), and byte/protocol/arena parsers (`ByteScanner`, numeric parsers, zero-copy KV/HTTP/CSV, and `parse_json_arena`) moved out of the core H standard library.

### CI & Tooling
- Added `.github/workflows/ci.yml` running `hlcheck`, the full 31-package `make test` suite (with Mesa Vulkan software drivers), `make test-c`, FreeBSD/macOS/Windows MSVC cross-compile checks on `ubuntu-latest`, and native Windows `hlc.exe test` (with `ilammy/msvc-dev-cmd@v1`) on `windows-latest`, and added `.gitattributes` (`* text=auto eol=lf`) so Windows checkouts preserve LF line endings for `hlcheck`.
- Added `CONTRIBUTING.md` documenting local build/test commands, package conventions, and OSI-permissive contribution guidelines.

### Libraries Deepened
- `hl_crypto`: Added pure-H post-quantum cryptography modules: NIST FIPS 203 ML-KEM (`ML-KEM-512`, `ML-KEM-768`, `ML-KEM-1024` in `src/ml_kem.hln`) with constant-time field arithmetic, §7.2/§7.3 key validation, and constant-time implicit rejection; IETF X-Wing hybrid KEM (`ML-KEM-768` + `X25519` in `src/xwing.hln`); and NIST FIPS 204 ML-DSA (`ML-DSA-44`, `ML-DSA-65`, `ML-DSA-87` in `src/ml_dsa.hln`) with deterministic and hedged signing, context-string domain separation, and hint verification, re-exported in `src/lib.hln` and cross-verified against OpenSSL 3.5.10 test vectors.
- `hl_gltf`: Added sparse accessor patching (with or without a base `bufferView`), glTF cameras (OpenGL and Vulkan projection matrices), skinning (`read_joints`, `read_weights`, `read_inverse_bind_matrices`, `compute_joint_matrices`), morph targets, tangent reading, animation keyframe sampling (`STEP`, `LINEAR` with quaternion slerp, `CUBICSPLINE`), flat/smooth normal generation, AABB helpers, `%XX` URI decoding, and `GltfBuilder` glTF/GLB v2 export (`hl_gltf/src/{lib,skin_anim,export}.hln`).
- `hl_redis`: Added `redis://`/`rediss://` URL parsing and `connect_url`, Sets, Sorted Sets, Streams, bulk/conditional Strings (`MGET`/`MSET`/`SET` options/`GETDEL`/`GETEX`/`APPEND`/`STRLEN`) and Keys (`UNLINK`/`RENAME`/`COPY`/`PERSIST`/`TYPE`/`PTTL`/`PEXPIRE`), full Hashes (`HGETALL`/`HMGET`/`HINCRBY`/`HSETNX`/`HLEN`), blocking list pops (`BLPOP`/`BRPOP`), cursor scans (`SCAN`/`HSCAN`/`SSCAN`/`ZSCAN`), Lua scripting (`EVAL`/`EVALSHA`/`SCRIPT`), full `PubSubEvent` handling (`PSUBSCRIBE`/`UNSUBSCRIBE`/`PUNSUBSCRIBE`), expanded `RedisPipeline`, and thread-safe `RedisPool` with `with_client[T]` (`hl_redis/src/{resp,client,pool,lib}.hln`).
- `hl_web`: Added `Cookie`/`Set-Cookie`/`parse_cookies`, `gzip_middleware`, Basic/Bearer auth helpers, `body_limit_middleware`, token-bucket `rate_limit_middleware`, `accepts` content negotiation, `ctx.json_body()`, custom 404/405/error hooks, static `ETag`/`304`/`Range`/`206`/`416`/`index_file`/`Cache-Control`, chunked transfer decoding with smuggling rejection, HTTP/1.1 keep-alive loop, and a zero-dependency bounded worker-pool server (`serve_listener_threaded`, `ServerHandle.shutdown()`) (`hl_web/src/{middleware,server,lib}.hln`).
- `hl_datetime`: Added RFC 8536 TZif v1–v4 binary parsing (`src/tzif.hln`), POSIX TZ rule evaluation (including negative DST and southern-hemisphere rules), a bundled 52-zone static IANA database alongside `/usr/share/zoneinfo` loading, `format_pattern`/`parse_pattern`, RFC 2822/5322 formatting/parsing, human durations, `@[nogc]` nanosecond timestamps, ISO-week inverse (`from_iso_week`), `nth_weekday_of_month`, business-day helpers, and `DateRange`/`DateTimeRange` (`hl_datetime/src/{tzif,format,lib}.hln`).
- `hl_xml`: Added W3C XML 1.0 Namespaces (`parse_ns`, `child_ns`, `find_all_ns`, `attr_ns`, `resolve_prefix`), DOM mutation and deep-clone APIs, streaming `XmlWriter` (`src/writer.hln`), and an XPath-lite selector (`src/query.hln`: `select`, `select_first`, `select_text`, `select_attr`).
- `hl_gamepad`: Added SDL2/3 `gamecontrollerdb.txt` parsing with 27 built-in controller mappings (`src/mapping.hln`), `@[nogc]` DualSense/DS4/generic USB HID report decoders with IMU and battery fields, macOS dynamic IOKit HID probing (`src/hid_macos.hln`), and an `InputMap` action/chord/axis/hold/repeat layer (`src/actions.hln`).
- `hl_tui`: Added `@[nogc]` East Asian/emoji `char_display_width` and `wide_cont` cell tracking with orphan clearing, SGR 1006/X10 mouse + bracketed paste + focus `TermEvent` parsing, `min`/`max`/`ratio`/`centered`/`split_grid` layout helpers, `draw_tabs`/`draw_scrollbar`/`draw_modal`/`draw_tree`/`ViewportState`, and `charts.hln` (`draw_sparkline`, `draw_bar_chart`, `draw_gauge`, `BrailleCanvas`).
- `hl_markdown`: Added YAML (`---`) and TOML (`+++`) frontmatter parsing, multi-line GFM footnotes, GFM §6.9 autolink literals, optional smart punctuation, `extract_toc`, `walk_blocks`, canonical `to_markdown` serialization, `to_html_with_code_hook`, and hardened XSS URL scheme entity normalization.
- `hl_sqlite`: Added incremental streaming `SqliteBlob`, custom SQL aggregate functions (`register_aggregate_fn`, `aggregate_context`), `query_one_row`, `query_map[T]`, transactional `batch_insert`, pragma and maintenance helpers (`pragma_i64`, `pragma_str`, `fts5_available`, `integrity_check`, `vacuum`, `explain_query_plan`), and a thread-safe WAL `SqlitePool`.
- `hl_pool`: Added timed waits (`*_timeout_ms`) across `Channel`, `Future`, `Semaphore`, `WaitGroup`, and `Latch`, monotonic `CancelToken` deadlines, bounded queue backpressure (`ThreadPoolConfig`), typed parallel helpers (`submit_result`, `parallel_map_array`, `parallel_reduce_*`, `parallel_filter_*`, `future_all`, `future_any`), `ScheduledExecutor`, and `@[nogc]` `AtomicFlag`.
- `hlgui`: Added theme presets (`theme_high_contrast`, `theme_with_accent` in `src/theme.hln`), `dpi_scale`, keyboard `shortcut` matching, and desktop tooling widgets (`table`, `tree_node`, `split_h`/`split_v`, `tooltip`, `toast`, `color_picker`, `number_drag_i64`/`f32`, `multiline_text_input`, `menu_bar`/`menu`/`menu_item`, `sparkline`, `plot_lines` in `src/widgets_ext.hln` and `src/ui.hln`).
- `hl_yaml`: Added YAML 1.2 Core Schema tags (`!!str`, `!!int`, `!!float`, `!!bool`, `!!null`, `!!seq`, `!!map`, `!!binary`) and custom `!tag` preservation, `YamlParseOptions` with `max_depth` and `max_alias_expansions` DoS limits, `to_json`/`from_json`, non-mutating `deep_merge`, `set_path`/`delete_path`, and `stringify_pretty`.
- `hl_cli`: Added range validators (`with_i64_range`, `with_f64_range`), delimited values, `with_default_missing`, `conflicts_with`, `requires_arg`, `ArgGroup`, `global_flag`/`global_opt`, `parse_with_defaults` (CLI > Env > Config > Default), `render_manpage`, and `render_markdown_help`.
- `hlwin`: Added `@[nogc]` 256-bit held-key bitset (`WinInput.keys_down`), portable `win_key_*` key codes, keymap translators (`evdev_to_win_key`, `x11_keysym_to_win_key`, `win32_vk_to_win_key`, `macos_vk_to_win_key`), press/release/focus-loss tracking, `CursorShape.hidden` with automatic pointer-lock cursor hiding/restoration, and `WinInput.window_focused` / `window_is_focused` across Wayland, X11, Win32, and Cocoa. Added optional Wayland `zxdg_decoration_manager_v1` server-side decorations (KDE KWin / Hyprland), `xdg_toplevel.set_app_id(title)`, and deferred cursor guarding when `wp_cursor_shape_device_v1` or `wl_pointer.enter` is absent (GNOME Mutter). Added a dynamic native macOS AppKit / CoreGraphics backend (`DisplayBackend.cocoa`, `hlwin/src/cocoa.hln`) alongside `hlwin/src/{events,wayland,x11,win32,window,lib}.hln`.

### Fixes
- `hlgpu`: Isolated `host_visible` vs device-only `VkMemBlock` pool matching in `vkc_suballoc_alloc` (fixing UMA/lavapipe staging overlap), added `buf.mem_offset` in the `vkc_map_write_at`/`vkc_map_read_at` unmapped fallback path, and updated `kernel_reduce_sum_subgroup_f32_builder` to loop over `num_sg` in strides of `subgroup_size` so reductions work when `num_sg > subgroup_size` (e.g. wave8/wave16).
- `hl_gltf`: Enforced `buffer.byteLength` bounds on `bufferView` reads, checked `U32` range on JSON integers, rejected explicit empty `inverseBindMatrices` accessors on non-empty skins, and restricted `data:` base64 detection to the header before the first comma.
- `hl_datetime`: Prevented `U64` underflow in `parse_iso_duration` near `I64::MAX` and bounded `%s` Unix timestamp parsing against `I64`/`I32` overflow.
- `hl_xml`: Fixed mid-path `//@attr` and `//text()` queries to include the context element itself.
- `hl_markdown`: Closed a numeric HTML-entity XSS bypass using >64 leading zeros in URL schemes, escaped `]` in link/image labels, and wrapped backslash URLs in `<...>` during `to_markdown`.
- `hl_yaml`: Deep-cloned resolved aliases to isolate `delete_path` mutations, enforced `max_depth` across chained aliases, and quoted literal `"<<"` mapping keys during emission.
- `hl_cli`: Prevented `false` env/config flags from satisfying `requires_arg` or required `ArgGroup`s, allowed `--help`/`--version` when env/config values are invalid, fixed troff `\e` uppercasing in `render_manpage`, and fenced backticks cleanly in `render_markdown_help`.
- `hl_sqlite`: Bound pooled reader handles to a per-pool atomic ID and validated ownership under `@read_mtx` before rolling back in `SqlitePool.release_reader`.
- `hl_redis`: Rejected malformed bracketed IPv6 URLs, enforced exact Pub/Sub frame arities, fixed `SET NX GET` reply semantics, skipped empty `DEL` in pipelines, widened `parse_resp_double` exponent range for subnormals, and required `PING == "PONG"` in `RedisPool.acquire` to evict `MULTI`-poisoned connections.
- `hl_web`: Rejected compound `Transfer-Encoding` headers, enforced `max_header_bytes` and RFC header syntax on chunk lines and trailers to block trailer smuggling, wired `ServerHandle.shutdown()` to close `ConnQueue` immediately (plus `::1` IPv6 wakeup), and bounded `RateLimiter` bucket map growth.
- `hl_pool`: Guarded `ScheduledExecutor` periodic intervals, `future_all_timeout_ms`, `parallel_for`/`parallel_reduce` chunk math, and `Semaphore.release_many` against integer overflow.
- `hl_gamepad`: Guarded `InputMap.update` against `dt_ms == 0` repeat spam and `U32` step wraparound, clamped `NaN` inside `[lo, hi]` in `clamp_unit_f32`, and rejected contradictory half-axes or binding-less `platform:` lines in `gamecontrollerdb.txt`.
- `hl_tui`: Filtered non-finite `F64` chart inputs, preserved split ANSI/mouse/bracketed-paste sequences across `read_event` reads, normalized orphaned `wide_cont` cells, fixed wide-glyph stepping in progress bars and text inputs, and prevented `I32`/`Usize` overflows in ratio layouts and viewport scrolling.
- `hlgui`: Guarded `ui_utf8_prev_char` on empty strings, rejected `NaN` in `set_scale`/`split_*`/`number_drag_f32`/charts, clamped deferred tooltips/menus/toasts/table headers inside tiny canvases, added saturating `I64` math in `number_drag_i64`, and added CRLF-aware cursor navigation and editing in `multiline_text_input`.
- `hl_audio`: Bound the narrowed `pcm_ptr` handle in `AlsaSink` setup (`hl_audio/src/sink.hln`) for `hlc 0.5.0` nested-branch nullable checking.

## 0.4.2

### New Packages
- `hlgpu`: Added the standalone pure-H Vulkan 1.1+ compute runtime (BSD 3-Clause), SPIR-V 1.3 `KernelBuilder`, structural verifier, pure-H disassembler, slab/free-list `VkDeviceMemory` sub-allocator, `VkPipelineCache` persistence, external Vulkan interop, and built-in math/ML/quantized compute kernels (`hlgpu/src/`).
- `hlflock`: Added the 100,000-bird murmuration demo (`hlflock/src/`) with both multi-threaded `@[nogc]` CPU spatial-hash boids (`--cpu`) and zero-copy `hlgpu` Vulkan compute boids (`--gpu`) writing `GlowTriInstance` directly into `hlgraphics`'s `VkStreamBuffer`.

### Libraries Updated
- `hltensor`: Added `TensorGpu` Vulkan compute backend (`hltensor/src/gpu.hln`, re-exported via `open_tensor_gpu`) built on `hlgpu` with VRAM-resident FP32/Q8_0/Q4_0 GEMV (matching `hltensor/src/quant.hln` block layouts with zero repacking), register-tiled FP32 GEMM, batched GEMM, RMSNorm, Softmax, SwiGLU, and RoPE, plus live GPU-vs-CPU parity tests.
- `hl_zbench`: Wired `hltensor` `TensorGpu` benchmarks into the `--tensor` suite (`hl_zbench/src/tensor_bench.hln`, `src/main.hln`) to report VRAM-resident GPU FP32/Q8_0/Q4_0 GEMV and FP32 register-tiled GEMM alongside CPU `QuantPool` results.
- `hlgraphics`: Added cross-platform `@[nogc]` Vulkan WSI swapchain presenter (`hlgraphics/src/vk_swapchain.hln`: `VkSwapchainRenderer`, `VkStreamBuffer`), added `STORAGE_BUFFER_BIT` alongside `VERTEX_BUFFER_BIT` on `VkStreamBuffer` and `VkRenderer3D` vertex buffers, and introduced zero-copy shared-device compute interop (`hlgraphics/src/vk_compute_interop.hln`: `vk_win_attach_compute`, `vk_win_wrap_stream_buffer`, `vk_win_stream_slot_binding`, `vk3d_attach_compute`, `vk3d_wrap_vertex_buffer`), plus live GPU zero-copy interop tests. Added `@[nogc]` UTF-8 codepoint decoding and a 1024-entry Unicode glyph cache (2 MB alpha pool) in `hlgraphics/src/font.hln`, expanded FreeType size/weight buckets to 16 (`10, 11, 12, 13, 14, 16, 18, 24` px regular and bold), added Roboto discovery, DejaVu fallback, and FreeBSD `/usr/local/lib/` library and font lookup paths.
- `hlshaders`: Added SPIR-V 1.3 GPU compute simulation kernels (`hlshaders/src/gpu_sim.hln`: `kernel_ocean_gerstner_f32` writing `Vertex3D` 9-float stride with analytic normals and `kernel_cloth_verlet_step_f32` Verlet cloth integrator with wind/gravity/pinning) and live GPU tests. Updated `spv_pack.hln` static arrays for `hlc 0.4.2`.
- `hl_image`: Added optional `ImageGpu` Vulkan compute filters (`hl_image/src/gpu_ops.hln`: bit-exact RGBA8 `grayscale` and `invert`, plus 2-pass separable `box_blur`) with live GPU-vs-CPU parity tests.
- `hl_physics`: Added optional `PhysicsGpu` batched ray-sphere intersection queries (`hl_physics/src/gpu_batch.hln`: `kernel_ray_sphere_batch_f32_builder`, `raycast_spheres_batch`) with live GPU-vs-CPU parity tests.
- `hl_sqlite`: Added FreeBSD `/usr/local/lib/libsqlite3.so` lookup paths.

### Fixes & Tooling Compatibility
- `hl_crypto`: Updated `StaticArray` `.as_slice` call sites in `src/{blake3,ed25519,aes_gcm}.hln` and `tests/{ed25519_test,hl_crypto_test}.hln` for `hlc 0.4.2` immutability rules.
- `hlwin`: Moved 4 KiB clipboard buffers in `WlWindow`, `X11Window`, `Win32Window`, and `Window` onto lazily allocated heap buffers freed on close and used `WlMsgBuf.zero()` directly in `wayland.hln` to eliminate large aggregate copies and speed up `-O2` compilation across `hlwin`, `hlgui`, and `hlflock`.
- `wiki/`: Updated all wiki guides for the 30-package collection (`hlgpu`, `hlflock`, and Vulkan compute backends).

## 0.4.1

### Fixes & Cross-OS Compatibility
- `hlev`: Added FreeBSD and macOS OS bindings (`hlev/src/os.hln`), a `kqueue` + self-pipe backend (`hlev/src/backend_bsd.hln`, wired in `hlev/src/core.hln`), and `CC ?= cc` in `hlev/Makefile`.
- `hlwin`: Fixed `SockAddrUn`, `Msghdr`, `cmsghdr`, `SOCK_CLOEXEC`, `SOL_SOCKET`, `MSG_DONTWAIT`, `MSG_NOSIGNAL`, and `MSG_CMSG_CLOEXEC` definitions across Linux, FreeBSD, and macOS in `hlwin/src/wayland.hln`, added `/usr/local/lib/libX11.so.6` and `libX11.so` fallback paths in `hlwin/src/x11.hln`, and updated `hlwin/tests/hlwin_test.hln` to use the platform-aware constants cleanly.
- `hltensor`, `hl_zbench`: Replaced GNU Make conditionals and shell functions in `Makefile` with POSIX `sh` architecture checks (`x86_64` and `amd64`) compatible with both BSD Make and GNU Make, and enabled x86_64/AArch64 SIMD kernels on FreeBSD in `hltensor/src/simd_x86.hln` and `hltensor/src/simd_arm64.hln`.
- `hl_tui`: Added FreeBSD and macOS `PosixTermios`, `TIOCGWINSZ`, raw-mode masks, and `VMIN`/`VTIME` indices in `hl_tui/src/term.hln`, enabling raw mode and terminal sizing across Linux, FreeBSD, and macOS.
- `hl_audio`: Enabled PipeWire, PulseAudio, and ALSA backend probing on FreeBSD alongside Linux with `/usr/local/lib/` library candidates (`hl_audio/src/sink.hln`, `hl_audio/src/lib.hln`).
- `hl_gamepad`: Added FreeBSD `evdev` support (`__error`, `O_NONBLOCK`, `EAGAIN`, and FreeBSD `_IOC` constants) across `hl_gamepad/src/evdev_linux.hln`, `hl_gamepad/src/lib.hln`, and `hl_gamepad/tests/hl_gamepad_test.hln`.

## 0.4.0

### New Packages
- `hl_gltf`: Pure-H glTF 2.0 and GLB v2 binary loader built on `std/json`, `std/base64`, `hl_linalg`, and `hl_image` with safe URI resolution, interleaved/normalized accessor readers, PBR materials, animations, iterative node world transforms, and embedded image decoding.
- `hl_tui`: Terminal UI library with 2D `Buffer`, control-character-sanitized minimal ANSI diff renderer, `Rect` layout splits, box/paragraph/list/table/progress/spinner/text-input widgets, ANSI key sequence parser, POSIX raw mode, and `VirtualTerminal`.
- `hl_web`: HTTP/1.1 web framework and server utilities with `:param`/`*wildcard` routing, 404/405 `Allow` handling, middleware chain (`cors`, `logger`, `security_headers`), query/form/multipart parsers, traversal-safe static file serving, SSE formatting, and pipelined keep-alive serving.
- `hl_redis`: Pure-H Redis RESP2/RESP3 wire codec and TCP/TLS `RedisClient` with bounded buffered reads, typed command helpers, `RedisPipeline`, transactions, and pub/sub.

### Libraries Deepened
- `hl_crypto`: Added pure-H RFC 8032 Ed25519 signing/verification, NIST SP 800-38D AES-128/256-GCM AEAD, and RFC 9106 Argon2id with parameter and length validation.
- `hl_image`: Added TGA encode/decode, Baseline JPEG (`SOF0`) decoder/encoder (4:4:4, 4:2:2, 4:2:0, grayscale, scan-order aware), Catmull-Rom bicubic resize, premultiply/unpremultiply alpha, and 16-bit and Adam7 interlaced PNG decode.
- `hl_sqlite`: Added transactional `Migration` runner (`PRAGMA user_version`), LRU `StmtCache`, dynamic custom SQL scalar functions via `std/ffi`, `table_exists`, `exec_params`, and `query_rows`.
- `hl_ws`: Added RFC 7692 `permessage-deflate` negotiation and framing, streaming fragmented send/receive with max message size limits, and ping/pong heartbeat tracking with buffered interleaved frames.
- `hlwin`: Added Wayland/X11 pointer lock and relative motion, clipboard read/write (Wayland `wl_data_device` and X11 `CLIPBOARD`/`UTF8_STRING`), UTF-8/editing key input and Ctrl shortcuts, and a dynamic Win32 backend (`src/win32.hln`).
- `hlgui`: Wired full `hlwin` input and clipboard hooks; added clip stack and `scroll_area`, `tabs`, `combo_box`, `modal`, `context_menu`, UTF-8 cursor/selection/clipboard `text_input`, and `Tab`/`Shift+Tab` focus cycling.
- `hl_physics`: Added collision layers/masks, sensor volumes with overlap events, body sleeping/waking, 3D `DistanceJoint3D`/`SpringJoint3D`/`HingeJoint3D`, sphere and capsule sweeps (including capsule-vs-capsule), and 2D rotational `Obb2D`.
- `hl_ecs`: Added `query4`/`intersect4`, `without` exclusion filters (`EntityFilter`), per-component change-detection ticks, staged `Scheduler`, and cycle-safe `Hierarchy` with recursive despawn.
- `hl_audio`: Added pure-H QOA codec, pure-H FLAC decoder (`CONSTANT`/`VERBATIM`/`FIXED`/`LPC`, Rice/Rice2, CRC-8/16), `BiquadFilter`, `DelayLine`, `SimpleReverb`, 3D spatial audio helpers, and dynamic PipeWire probing.

### Fixes
- `hl_crypto`: Guarded `argon2id_hash_with_ad` against `U32` parallelism/length overflows and enforced NIST SP 800-38D AES-GCM length bounds.
- `hl_image`: Fixed JPEG `SOS` component scan-order decoding, rejected duplicate `SOF0`/`SOS` selectors, and rejected duplicate PNG `PLTE`/`tRNS` chunks.
- `hl_sqlite`: Validated `journal_mode` allowlist, rolled back open transactions on `commit()` failure in `transaction`/`with_transaction`, and enforced 32-bit `PRAGMA user_version` bounds.
- `hl_ws`: Fixed `close_handshake` socket cleanup on validation errors, `client_key`/extra-header CRLF checks, `server_no_context_takeover` / unsolicited extension validation, and `close_sent` guard in `recv_frame_limited`.
- `hlwin`: Fixed Wayland retired data-source fd FIFO cleanup, MIME offer priority, empty clipboard clearing, X11 Latin-1 decoding, and Win32 `GlobalFree`/`CF_UNICODETEXT`/`GWLP_USERDATA` handling.
- `hlgui`: Fixed `modal` preserving the full outer canvas clip stack, UTF-8 boundary snapping on truncation, and modal overlay hit-test blocking.
- `hl_physics`: Stabilized `DistanceJoint3D` velocity damping, guarded tiny-radius sphere inertia inversion, and guarded self-joints.
- `hl_ecs`: Fixed `Hierarchy.set_parent` to roll back on stale-entity insert failure.
- `hl_audio`: Fixed `DelayLine` sub-sample `(0, 1)` fractional interpolation, QOA frame-header LMS clamping, and FLAC per-frame `ss_code` normalization / `min_block_size` clamping.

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
