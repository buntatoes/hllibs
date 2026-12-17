# hl_web

An HTTP/1.1 web framework and concurrent server library written in H with zero external package dependencies.

`hl_web` provides URL pattern routing (`:param` parameters, `*wildcard` suffixes, route groups, customizable 404/405/error handlers, and automatic `Allow` headers), request/response/context helpers (cookies, JSON body parsing, query/form/multipart parsing, content negotiation), composable middleware (CORS, logging, security headers, gzip response compression, HTTP Basic and Bearer auth, body size limits, and thread-safe token-bucket rate limiting), static file serving (MIME detection, path-traversal and symlink containment checks, directory index files, `Cache-Control`, weak `ETag`/`304 Not Modified`, and HTTP `Range`/`206`/`416`), Server-Sent Events (SSE), and a multi-threaded HTTP/1.1 TCP server over `std/net`, `std/http`, `std/thread`, and `std/sync` supporting chunked request decoding, smuggling rejection, keep-alive limits, and clean shutdown via `ServerHandle`. Server connections use plain TCP (HTTP/1.1 only; TLS termination is not included because `std/tls` is client-only).

## API Overview

- **Routing & App**: `App` (`get`, `post`, `put`, `patch`, `delete`, `head`, `options`, `route`, `group`, `use`, `on_not_found`, `on_method_not_allowed`, `on_error`, `handle_error`, `mount_static`, `mount_static_with_config`, `handle_request`, `serve_conn`, `serve_conn_with_config`, `serve_once`, `serve_listener`, `serve_listener_threaded`, `serve`, `serve_threaded`), `RouteGroup`
- **Request, Response & Context**: `WebRequest` (`header`, `set_header`, `param`, `query`, `cookie`, `cookies`, `form_params`, `multipart_parts`), `make_request`, `from_http_request`, `WebResponse` (`set_header`, `add_header`, `header`, `headers_all`, `set_cookie`, `set_cookie_obj`), `Context` (`method`, `path`, `body`, `header`, `param`, `query`, `cookie`, `cookies`, `json_body`, `set_local`, `get_local`, `set_error`, `error`), `status_reason`, `response`, `text`, `html`, `json`, `bytes`, `redirect`, `status_only`, `format_web_response`
- **Cookies & Content Negotiation**: `SameSite`, `CookiePair`, `Cookie`, `default_cookie`, `format_set_cookie`, `parse_cookies`, `accepts`
- **Form & Multipart Parsing**: `percent_decode`, `parse_query`, `parse_form_urlencoded`, `MultipartPart`, `extract_multipart_boundary`, `parse_multipart`
- **Middleware**: `Handler`, `Next`, `Middleware`, `ErrorHandler`, `CorsConfig`, `default_cors_config`, `cors_middleware`, `logger_middleware`, `security_headers_middleware`, `GzipConfig`, `default_gzip_config`, `gzip_middleware`, `basic_auth_middleware`, `bearer_auth_middleware`, `body_limit_middleware`, `RateLimitConfig`, `default_rate_limit_config`, `RateLimiter`, `rate_limit_middleware`, `rate_limit_middleware_with_limiter`
- **Static Files**: `StaticConfig`, `default_static_config`, `static_dir`, `static_dir_with_config`, `mime_type_for_path`, `sanitize_static_rel_path`
- **Concurrent HTTP/1.1 Server**: `ServerConfig`, `default_server_config`, `ServerHandle` (`shutdown`, `is_running`, `active_connections`, `requests_served`), `read_request_with_config`, `serve_conn_with_config`, `serve_listener_threaded`, `serve_threaded`
- **Server-Sent Events**: `SseEvent`, `format_sse_event`, `sse_response`

## Testing

```sh
make build test
```

## License

Apache-2.0 — see [LICENSE](../LICENSE).
