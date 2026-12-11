# hl_web

An HTTP/1.1 web framework and server utility library written in H.

`hl_web` provides URL pattern routing (`:param` parameters, `*wildcard` suffixes, route groups, and automatic 404 vs. 405 `Allow` responses), request and response helpers, query string and `application/x-www-form-urlencoded` parsing, `multipart/form-data` parsing, composable middleware with built-in CORS, logging, and security-header middlewares, static file serving with MIME detection and path-traversal checks, Server-Sent Events (SSE) formatting, and an HTTP/1.1 TCP server over `std/net` and `std/http`. Server connections use plain TCP (HTTP/1.1 only; TLS termination is not included because `std/tls` is client-only).

## API Overview

- **Routing & App**: `App` (`get`, `post`, `put`, `patch`, `delete`, `head`, `options`, `route`, `group`, `use`, `mount_static`, `handle_request`, `serve_conn`, `serve_once`, `serve_listener`, `serve`), `RouteGroup`
- **Request & Response**: `WebRequest` (`header`, `set_header`, `param`, `query`, `form_params`, `multipart_parts`), `make_request`, `from_http_request`, `WebResponse` (`set_header`, `add_header`, `header`, `headers_all`, `set_cookie`), `Context` (`method`, `path`, `body`, `header`, `param`, `query`, `set_local`, `get_local`), `status_reason`, `response`, `text`, `html`, `json`, `bytes`, `redirect`, `status_only`, `format_web_response`
- **Form & Multipart Parsing**: `percent_decode`, `parse_query`, `parse_form_urlencoded`, `MultipartPart`, `extract_multipart_boundary`, `parse_multipart`
- **Middleware**: `Handler`, `Next`, `Middleware`, `CorsConfig`, `default_cors_config`, `cors_middleware`, `logger_middleware`, `security_headers_middleware`
- **Static Files**: `static_dir`, `mime_type_for_path`, `sanitize_static_rel_path`
- **Server-Sent Events**: `SseEvent`, `format_sse_event`, `sse_response`

## Testing

```sh
make build test
```

## License

Apache-2.0 — see [LICENSE](../LICENSE).
