/* SPDX-License-Identifier: Apache-2.0
 * Copyright (c) 2026 buntatoes
 *
 * C11 consumer smoke test against include/hlev.h and libhlev / hlev.dll.
 */

#include "hlev.h"

#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#if defined(_WIN32)
#  include <windows.h>
#else
#  include <pthread.h>
#endif

typedef struct {
  HlevLoop *loop;
  HlevTimer *guard;
  int timers_fired;
  int repeats;
  int closed_count;
  int async_fired;
  int hook_mask;
  HlevHook *idle;
  HlevHook *prepare;
  HlevHook *check;
  int64_t srv_fd;
  int64_t cli_fd;
  int64_t peer_fd;
  HlevPoll *srv_poll;
  HlevPoll *cli_poll;
  HlevPoll *peer_poll;
  int sent_ping;
  int got_pong;
} SmokeCtx;

static void on_close_inc(void *handle, void *ud) {
  (void)handle;
  SmokeCtx *ctx = (SmokeCtx *)ud;
  ctx->closed_count++;
}

static void on_oneshot_timer(void *handle, void *ud) {
  SmokeCtx *ctx = (SmokeCtx *)ud;
  ctx->timers_fired++;
  hlev_timer_close((HlevTimer *)handle, on_close_inc);
}

static void on_guard_timeout(void *handle, void *ud) {
  (void)handle;
  SmokeCtx *ctx = (SmokeCtx *)ud;
  hlev_loop_stop(ctx->loop);
}

static void on_repeat_timer(void *handle, void *ud) {
  SmokeCtx *ctx = (SmokeCtx *)ud;
  ctx->repeats++;
  if (ctx->repeats >= 3) {
    hlev_timer_stop((HlevTimer *)handle);
    hlev_timer_close((HlevTimer *)handle, on_close_inc);
  }
}

static void on_prepare(void *h, void *ud) {
  (void)h;
  ((SmokeCtx *)ud)->hook_mask |= 1;
}

static void on_idle(void *h, void *ud) {
  (void)h;
  ((SmokeCtx *)ud)->hook_mask |= 2;
}

static void on_check(void *h, void *ud) {
  (void)h;
  SmokeCtx *ctx = (SmokeCtx *)ud;
  ctx->hook_mask |= 4;
  hlev_hook_stop(ctx->prepare);
  hlev_hook_stop(ctx->idle);
  hlev_hook_stop(ctx->check);
}

static void on_async(void *handle, void *ud) {
  SmokeCtx *ctx = (SmokeCtx *)ud;
  ctx->async_fired++;
  hlev_async_close((HlevAsync *)handle, NULL);
  if (ctx->guard != NULL) {
    hlev_timer_close(ctx->guard, NULL);
    ctx->guard = NULL;
  }
}

static void on_peer_io(void *handle, int32_t status, int32_t events, void *ud) {
  (void)handle;
  (void)status;
  SmokeCtx *ctx = (SmokeCtx *)ud;
  uint8_t buf[32];
  if ((events & HLEV_READABLE) != 0) {
    int64_t n = hlev_sock_read(ctx->peer_fd, buf, sizeof(buf));
    if (n == 4 && memcmp(buf, "ping", 4) == 0) {
      hlev_sock_write(ctx->peer_fd, (const uint8_t *)"pong", 4);
      hlev_poll_stop(ctx->peer_poll);
      hlev_poll_stop(ctx->srv_poll);
    }
  }
}

static void on_srv_io(void *handle, int32_t status, int32_t events, void *ud) {
  (void)handle;
  (void)status;
  (void)events;
  SmokeCtx *ctx = (SmokeCtx *)ud;
  int64_t c = hlev_tcp_accept(ctx->srv_fd);
  if (c >= 0) {
    ctx->peer_fd = c;
    ctx->peer_poll = hlev_poll_new(ctx->loop, c);
    assert(ctx->peer_poll != NULL);
    assert(hlev_poll_start(ctx->peer_poll, HLEV_READABLE, on_peer_io, ctx) == HLEV_OK);
  }
}

static void on_cli_io(void *handle, int32_t status, int32_t events, void *ud) {
  (void)handle;
  (void)status;
  SmokeCtx *ctx = (SmokeCtx *)ud;
  if (!ctx->sent_ping && (events & HLEV_WRITABLE) != 0) {
    assert(hlev_tcp_connect_status(ctx->cli_fd) == HLEV_OK);
    assert(hlev_sock_write(ctx->cli_fd, (const uint8_t *)"ping", 4) == 4);
    ctx->sent_ping = 1;
    assert(hlev_poll_start(ctx->cli_poll, HLEV_READABLE, on_cli_io, ctx) == HLEV_OK);
    return;
  }
  if (ctx->sent_ping && (events & HLEV_READABLE) != 0) {
    uint8_t buf[32];
    int64_t n = hlev_sock_read(ctx->cli_fd, buf, sizeof(buf));
    if (n == 4 && memcmp(buf, "pong", 4) == 0) {
      ctx->got_pong = 1;
      hlev_poll_stop(ctx->cli_poll);
    }
  }
}

#if defined(_WIN32)
static DWORD WINAPI async_sender_thread(LPVOID arg) {
  HlevAsync *a = (HlevAsync *)arg;
  hlev_sleep_ms(15);
  hlev_async_send(a);
  return 0;
}
#else
static void *async_sender_thread(void *arg) {
  HlevAsync *a = (HlevAsync *)arg;
  hlev_sleep_ms(15);
  hlev_async_send(a);
  return NULL;
}
#endif

int main(void) {
  assert(hlev_version_number() == ((HLEV_VERSION_MAJOR << 16) |
                                   (HLEV_VERSION_MINOR << 8) |
                                    HLEV_VERSION_PATCH));
  uint64_t t0 = hlev_now_ms();
  hlev_sleep_ms(5);
  assert(hlev_now_ms() >= t0);

  HlevLoop *loop = hlev_loop_new();
  assert(loop != NULL);

  SmokeCtx ctx;
  memset(&ctx, 0, sizeof(ctx));
  ctx.loop = loop;
  ctx.srv_fd = -1;
  ctx.cli_fd = -1;
  ctx.peer_fd = -1;

  HlevTimer *t_one = hlev_timer_new(loop);
  HlevTimer *t_rep = hlev_timer_new(loop);
  assert(t_one != NULL && t_rep != NULL);
  assert(hlev_timer_start(t_one, on_oneshot_timer, &ctx, 5, 0) == HLEV_OK);
  assert(hlev_timer_start(t_rep, on_repeat_timer, &ctx, 3, 3) == HLEV_OK);

  ctx.prepare = hlev_prepare_new(loop);
  ctx.idle = hlev_idle_new(loop);
  ctx.check = hlev_check_new(loop);
  assert(ctx.prepare && ctx.idle && ctx.check);
  assert(hlev_hook_start(ctx.prepare, on_prepare, &ctx) == HLEV_OK);
  assert(hlev_hook_start(ctx.idle, on_idle, &ctx) == HLEV_OK);
  assert(hlev_hook_start(ctx.check, on_check, &ctx) == HLEV_OK);

  assert(hlev_loop_run(loop, HLEV_RUN_DEFAULT) == 0);
  assert(ctx.timers_fired == 1);
  assert(ctx.repeats == 3);
  assert(ctx.closed_count == 2);
  assert(ctx.hook_mask == 7);

  /* Close and free used timers + hooks before next phase */
  hlev_timer_free(t_one);
  hlev_timer_free(t_rep);
  hlev_hook_free(ctx.prepare);
  hlev_hook_free(ctx.idle);
  hlev_hook_free(ctx.check);

  /* Cross-thread async wakeup */
  HlevAsync *aw = hlev_async_new(loop, on_async, &ctx);
  assert(aw != NULL);
  HlevTimer *guard = hlev_timer_new(loop);
  assert(guard != NULL);
  ctx.guard = guard;
  assert(hlev_timer_start(guard, on_guard_timeout, &ctx, 2000, 0) == HLEV_OK);
#if defined(_WIN32)
  HANDLE th = CreateThread(NULL, 0, async_sender_thread, aw, 0, NULL);
  assert(th != NULL);
#else
  pthread_t th;
  assert(pthread_create(&th, NULL, async_sender_thread, aw) == 0);
#endif
  assert(hlev_loop_run(loop, HLEV_RUN_DEFAULT) == 0);
#if defined(_WIN32)
  WaitForSingleObject(th, INFINITE);
  CloseHandle(th);
#else
  pthread_join(th, NULL);
#endif
  assert(ctx.async_fired == 1);
  hlev_async_free(aw);
  hlev_timer_free(guard);

  /* Async TCP loopback ping-pong via C ABI */
  ctx.srv_fd = hlev_tcp_listen("127.0.0.1", 0, 16);
  assert(ctx.srv_fd >= 0);
  uint16_t port = hlev_sock_local_port(ctx.srv_fd);
  assert(port > 0);
  int32_t in_prog = 0;
  ctx.cli_fd = hlev_tcp_connect("127.0.0.1", port, &in_prog);
  assert(ctx.cli_fd >= 0);

  ctx.srv_poll = hlev_poll_new(loop, ctx.srv_fd);
  ctx.cli_poll = hlev_poll_new(loop, ctx.cli_fd);
  assert(ctx.srv_poll && ctx.cli_poll);
  assert(hlev_poll_start(ctx.srv_poll, HLEV_READABLE, on_srv_io, &ctx) == HLEV_OK);
  assert(hlev_poll_start(ctx.cli_poll, HLEV_WRITABLE | HLEV_READABLE, on_cli_io, &ctx) == HLEV_OK);
  assert(hlev_loop_run(loop, HLEV_RUN_DEFAULT) == 0);
  assert(ctx.got_pong == 1);

  hlev_poll_free(ctx.peer_poll);
  hlev_poll_free(ctx.cli_poll);
  hlev_poll_free(ctx.srv_poll);
  hlev_sock_close(ctx.peer_fd);
  hlev_sock_close(ctx.cli_fd);
  hlev_sock_close(ctx.srv_fd);

  /* UDP loopback C ABI check */
  int64_t udp_rx = hlev_udp_bind("127.0.0.1", 0);
  int64_t udp_tx = hlev_udp_bind("127.0.0.1", 0);
  assert(udp_rx >= 0 && udp_tx >= 0);
  uint16_t up = hlev_sock_local_port(udp_rx);
  assert(up > 0);
  assert(hlev_udp_send(udp_tx, "127.0.0.1", up, (const uint8_t *)"hi", 2) == 2);
  uint8_t ubuf[8];
  uint16_t src_p = 0;
  int64_t un = -1;
  for (int i = 0; i < 20; i++) {
    un = hlev_udp_recv(udp_rx, ubuf, sizeof(ubuf), &src_p);
    if (un > 0)
      break;
    hlev_sleep_ms(1);
  }
  assert(un == 2 && memcmp(ubuf, "hi", 2) == 0);
  assert(src_p == hlev_sock_local_port(udp_tx));
  hlev_sock_close(udp_rx);
  hlev_sock_close(udp_tx);

  assert(hlev_loop_close(loop) == HLEV_OK);
  hlev_loop_free(loop);
  printf("capi_smoke: all assertions passed.\n");
  return 0;
}
