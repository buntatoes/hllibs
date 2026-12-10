# hl_ws

An RFC 6455 WebSocket client and server library written in H.

`hl_ws` implements RFC 6455 WebSocket framing, `@[nogc]` header packing/unpacking and XOR masking, `Sec-WebSocket-Accept` key derivation (`std/hash/sha1` + Base64), HTTP/1.1 Upgrade handshake parsing/formatting, and `WsConn` over `std/net` `TcpStream` (plain `ws://` TCP; `wss://` TLS server framing is not included because `std/tls` is client-only).

## API Overview

- `WsOpcode`: `cont (0)`, `text (1)`, `bin (2)`, `close (8)`, `ping (9)`, `pong (10)`
- Framing (`@[nogc]`): `WsFrameHeader`, `pack_frame_header`, `unpack_frame_header`, `apply_mask`, `header_size_for`, plus `encode_frame` / `decode_frame`
- Key derivation & Base64: `compute_accept_key`, `base64_encode`, `base64_decode`, `generate_ws_key`
- Handshake & URL: `parse_ws_url`, `format_upgrade_request`, `parse_upgrade_request`, `format_upgrade_response`, `parse_upgrade_response`
- Connections: `connect_url`, `handshake`, `accept_conn`, `accept_conn_with_request`, `WsConn` (`send_text`, `send_binary`, `send_ping`, `send_pong`, `send_close`, `send_frame`, `recv_frame`, `close`)

## Testing

```sh
make test
```

## License

Apache-2.0 — see [LICENSE](LICENSE).
