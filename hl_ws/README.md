# hl_ws

An RFC 6455 / RFC 7692 WebSocket client and server library written in H.

`hl_ws` implements RFC 6455 WebSocket framing, `@[nogc]` header packing/unpacking and XOR masking, `Sec-WebSocket-Accept` key derivation (`std/hash/sha1` + Base64), HTTP/1.1 Upgrade handshake with subprotocol and RFC 7692 `permessage-deflate` negotiation (`std/compress/flate`), streaming fragment send/receive with configurable max message size limits, heartbeat/keepalive tracking, UTF-8 and close-code validation, and `WsConn` over `std/net` `TcpStream` (`ws://`) or client-side `std/tls` `TlsStream` (`wss://`; server-side TLS is not included because `std/tls` is client-only).

## API Overview

- `WsOpcode`: `cont (0)`, `text (1)`, `bin (2)`, `close (8)`, `ping (9)`, `pong (10)`
- Framing (`@[nogc]`): `WsFrameHeader`, `pack_frame_header`, `pack_frame_header_rsv`, `unpack_frame_header`, `unpack_frame_header_ext`, `apply_mask`, `header_size_for`, `is_valid_utf8`, `is_valid_close_code`, plus `encode_frame` / `encode_frame_rsv` / `decode_frame` / `decode_frame_ext`
- `permessage-deflate` (RFC 7692): `offer_has_permessage_deflate`, `negotiate_deflate_extension`, `deflate_compress_message`, `deflate_decompress_message`, `connect_deflate`, `accept_conn_deflate`
- Key derivation & Base64: `compute_accept_key`, `base64_encode`, `base64_decode`, `generate_ws_key`
- Handshake & URL: `parse_ws_url`, `format_upgrade_request`, `format_upgrade_request_with`, `parse_upgrade_request`, `format_upgrade_response`, `parse_upgrade_response`, `parse_upgrade_response_proto`, `parse_upgrade_response_details`, `negotiate_protocol`
- Connections & Streaming: `connect_url`, `connect_with`, `handshake`, `handshake_with`, `handshake_tls`, `accept_conn`, `accept_conn_with_request`, `accept_conn_with_protocols`, `WsConn` (`send_text`, `send_binary`, `send_fragment_start`, `send_fragment_cont`, `send_fragment_end`, `send_ping`, `send_ping_with_id`, `ping_roundtrip`, `send_pong`, `send_close`, `close_handshake`, `send_frame`, `recv_raw_frame`, `recv_stream_frame`, `recv_frame`, `recv_frame_limited`, `recv_message`, `recv_message_limited`, `set_max_message_size`, `set_heartbeat`, `check_alive`, `needs_ping`, `last_pong_time_ms`, `is_deflate_enabled`, `close`)
- Heartbeat: `HeartbeatConfig`, `default_heartbeat_config`

## Testing

```sh
make test
```

## License

Apache-2.0 — see [LICENSE](LICENSE).
