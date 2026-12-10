/* SPDX-License-Identifier: Apache-2.0
 * Copyright (c) 2026 buntatoes
 *
 * Public C11/C++ ABI header for hlev (implemented in Pure H).
 */

#ifndef HLEV_H
#define HLEV_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#if defined(_WIN32)
#  if defined(HLEV_STATIC)
#    define HLEV_API
#  else
#    define HLEV_API __declspec(dllimport)
#  endif
#else
#  define HLEV_API
#endif

#define HLEV_VERSION_MAJOR 0U
#define HLEV_VERSION_MINOR 1U
#define HLEV_VERSION_PATCH 0U

typedef enum HlevRunMode {
  HLEV_RUN_DEFAULT = 0,
  HLEV_RUN_ONCE = 1,
  HLEV_RUN_NOWAIT = 2
} HlevRunMode;

typedef enum HlevHandleKind {
  HLEV_HANDLE_UNKNOWN = 0,
  HLEV_HANDLE_TIMER = 1,
  HLEV_HANDLE_ASYNC = 2,
  HLEV_HANDLE_POLL = 3,
  HLEV_HANDLE_IDLE = 4,
  HLEV_HANDLE_PREPARE = 5,
  HLEV_HANDLE_CHECK = 6
} HlevHandleKind;

enum {
  HLEV_READABLE = 1,
  HLEV_WRITABLE = 2,
  HLEV_ERR = 4,
  HLEV_HUP = 8
};

enum {
  HLEV_OK = 0,
  HLEV_ERR_INVAL = -1,
  HLEV_ERR_NOMEM = -2,
  HLEV_ERR_AGAIN = -3,
  HLEV_ERR_IO = -4,
  HLEV_ERR_BUSY = -5,
  HLEV_ERR_CLOSED = -6,
  HLEV_ERR_NOSYS = -7,
  HLEV_ERR_EXISTS = -8,
  HLEV_ERR_NOTFOUND = -9
};

typedef struct HlevLoop HlevLoop;
typedef struct HlevTimer HlevTimer;
typedef struct HlevAsync HlevAsync;
typedef struct HlevPoll HlevPoll;
typedef struct HlevHook HlevHook;

typedef void (*hlev_cb)(void *handle, void *user_data);
typedef void (*hlev_poll_cb)(void *handle, int32_t status, int32_t events, void *user_data);

/* Version and monotonic clock */
HLEV_API uint32_t hlev_version_number(void);
HLEV_API uint64_t hlev_now_ms(void);
HLEV_API void hlev_sleep_ms(uint32_t ms);

/* Loop lifecycle */
HLEV_API HlevLoop *hlev_loop_new(void);
HLEV_API int32_t hlev_loop_close(HlevLoop *loop);
HLEV_API void hlev_loop_free(HlevLoop *loop);
HLEV_API int32_t hlev_loop_run(HlevLoop *loop, int32_t mode);
HLEV_API void hlev_loop_stop(HlevLoop *loop);
HLEV_API uint64_t hlev_loop_now(HlevLoop *loop);
HLEV_API void hlev_loop_update_time(HlevLoop *loop);
HLEV_API int32_t hlev_loop_alive(HlevLoop *loop);

/* Common handle helpers */
HLEV_API void hlev_ref(void *handle);
HLEV_API void hlev_unref(void *handle);
HLEV_API int32_t hlev_is_active(void *handle);
HLEV_API int32_t hlev_is_closing(void *handle);
HLEV_API void hlev_set_data(void *handle, void *user_data);
HLEV_API void *hlev_get_data(void *handle);

/* Timers */
HLEV_API HlevTimer *hlev_timer_new(HlevLoop *loop);
HLEV_API int32_t hlev_timer_start(HlevTimer *timer, hlev_cb cb, void *user_data,
                                  uint64_t timeout_ms, uint64_t repeat_ms);
HLEV_API int32_t hlev_timer_stop(HlevTimer *timer);
HLEV_API int32_t hlev_timer_again(HlevTimer *timer);
HLEV_API void hlev_timer_set_repeat(HlevTimer *timer, uint64_t repeat_ms);
HLEV_API uint64_t hlev_timer_get_repeat(HlevTimer *timer);
HLEV_API void hlev_timer_close(HlevTimer *timer, hlev_cb close_cb);
HLEV_API void hlev_timer_free(HlevTimer *timer);

/* Cross-thread async wakeups */
HLEV_API HlevAsync *hlev_async_new(HlevLoop *loop, hlev_cb cb, void *user_data);
HLEV_API int32_t hlev_async_send(HlevAsync *async);
HLEV_API void hlev_async_close(HlevAsync *async, hlev_cb close_cb);
HLEV_API void hlev_async_free(HlevAsync *async);

/* File descriptor / socket readiness watchers */
HLEV_API HlevPoll *hlev_poll_new(HlevLoop *loop, int64_t fd);
HLEV_API int32_t hlev_poll_start(HlevPoll *poll, int32_t events, hlev_poll_cb cb,
                                 void *user_data);
HLEV_API int32_t hlev_poll_stop(HlevPoll *poll);
HLEV_API void hlev_poll_close(HlevPoll *poll, hlev_cb close_cb);
HLEV_API void hlev_poll_free(HlevPoll *poll);

/* Loop phase hooks (idle, prepare, check) */
HLEV_API HlevHook *hlev_hook_new(HlevLoop *loop, int32_t kind);
HLEV_API HlevHook *hlev_idle_new(HlevLoop *loop);
HLEV_API HlevHook *hlev_prepare_new(HlevLoop *loop);
HLEV_API HlevHook *hlev_check_new(HlevLoop *loop);
HLEV_API int32_t hlev_hook_start(HlevHook *hook, hlev_cb cb, void *user_data);
HLEV_API int32_t hlev_hook_stop(HlevHook *hook);
HLEV_API void hlev_hook_close(HlevHook *hook, hlev_cb close_cb);
HLEV_API void hlev_hook_free(HlevHook *hook);

/* Non-blocking IPv4 TCP/UDP socket utilities */
HLEV_API int32_t hlev_sock_set_nonblock(int64_t fd);
HLEV_API void hlev_sock_close(int64_t fd);
HLEV_API uint16_t hlev_sock_local_port(int64_t fd);
HLEV_API int64_t hlev_tcp_listen(const char *ip, uint16_t port, int32_t backlog);
HLEV_API int64_t hlev_tcp_accept(int64_t listen_fd);
HLEV_API int64_t hlev_tcp_connect(const char *ip, uint16_t port,
                                  int32_t *out_in_progress);
HLEV_API int32_t hlev_tcp_connect_status(int64_t fd);
HLEV_API int64_t hlev_sock_read(int64_t fd, uint8_t *buf, size_t len);
HLEV_API int64_t hlev_sock_write(int64_t fd, const uint8_t *buf, size_t len);
HLEV_API int64_t hlev_udp_bind(const char *ip, uint16_t port);
HLEV_API int64_t hlev_udp_send(int64_t fd, const char *ip, uint16_t port,
                               const uint8_t *buf, size_t len);
HLEV_API int64_t hlev_udp_recv(int64_t fd, uint8_t *buf, size_t len,
                               uint16_t *out_port);

#ifdef __cplusplus
}
#endif

#endif /* HLEV_H */
