/* P151: what a translated boot-slice module needs from its host. The imports are implemented once in
   wasm_host.c; wasm_host_wasm2c.c and wasm_host_w2c2.c bind them to each translator's symbol names. */
#ifndef WASM_HOST_H
#define WASM_HOST_H
#include <stdint.h>

/* supplied by the translator binding: linear memory and the module's exports */
void nh_instantiate(void);
void nh_run_guarded(void (*body)(void)); /* turns a wasm trap into a message and exit 134 */
uint8_t *nh_mem(void);
uint64_t nh_mem_size(void);
int nh_mem_grow(uint64_t pages); /* 0 on failure */
void nh_call_ctors(void);
uint32_t nh_call_main(uint32_t argc, uint32_t argv);
void nh_call_funcs_on_exit(void);
void nh_stack_init(void);
uint32_t nh_stack_base(void);
uint32_t nh_stack_end(void);
void nh_set_stack_limits(uint32_t base, uint32_t end);
uint32_t nh_stack_alloc(uint32_t size);

/* the imports (guest pointers and integers as the module passes them) */
void nh_exit(uint32_t code);
void nh_proc_exit(uint32_t code);
void nh_abort(void);
void nh_stack_overflow(uint32_t sp);
uint32_t nh_resize_heap(uint32_t size);
uint32_t nh_environ_sizes_get(uint32_t count, uint32_t bytes);
uint32_t nh_environ_get(uint32_t env, uint32_t buf);
uint32_t nh_clock_time_get(uint32_t clock, uint64_t precision, uint32_t out);
double nh_get_now(void);
void nh_sleep_ms(double ms);
double nh_date_now(void);
uint32_t nh_fd_fdstat_get(uint32_t fd, uint32_t out);
uint32_t nh_localtime(uint64_t time, uint32_t tm);
void nh_tzset(uint32_t timezone_, uint32_t daylight_, uint32_t std_name, uint32_t dst_name);
uint32_t nh_fd_close(uint32_t fd);
uint32_t nh_fd_read(uint32_t fd, uint32_t iov, uint32_t count, uint32_t done);
uint32_t nh_fd_write(uint32_t fd, uint32_t iov, uint32_t count, uint32_t done);
uint32_t nh_fd_seek(uint32_t fd, uint64_t offset, uint32_t whence, uint32_t out);
uint32_t nh_fd_sync(uint32_t fd);
uint32_t nh_openat(uint32_t dirfd, uint32_t path, uint32_t flags, uint32_t varargs);
uint32_t nh_fcntl(uint32_t fd, uint32_t cmd, uint32_t varargs);
uint32_t nh_ioctl(uint32_t fd, uint32_t op, uint32_t varargs);
uint32_t nh_mkdirat(uint32_t dirfd, uint32_t path, uint32_t mode);
uint32_t nh_getdents(uint32_t fd, uint32_t out, uint32_t count);
uint32_t nh_unlinkat(uint32_t dirfd, uint32_t path, uint32_t flags);
uint32_t nh_renameat(uint32_t olddirfd, uint32_t oldpath, uint32_t newdirfd, uint32_t newpath);
uint32_t nh_rmdir(uint32_t path);
uint32_t nh_stat(uint32_t path, uint32_t buf);
uint32_t nh_lstat(uint32_t path, uint32_t buf);
uint32_t nh_fstat(uint32_t fd, uint32_t buf);
uint32_t nh_fstatat(uint32_t dirfd, uint32_t path, uint32_t buf, uint32_t flags);

/* P165: renderer HAL imports (wasm_host_hal.c) */
uint32_t nh_hal_create(int32_t, int32_t, float, float, int32_t);
int nh_window_state(int *w, int *h, int *fullscreen);   /* P205 */
uint32_t nh_current_frame(void);   /* P209 (wasm_host_player.c) */
/* P199 Options VIDEO. v: scale 1-5 or 6 = FIT, 2D and 3D texture filter (PORT_TF_*). load fills v and says where the
   scale and the filters came from; store writes game.ini (the player only). */
int32_t nh_hal_video(int32_t op, int32_t value);
void nh_video_load(int v[4], const char *from[2]);   /* render scale, 2D and 3D filter, 16:9 (P145) */
void nh_video_store(const int v[4]);
void nh_hal_destroy(void);
uint32_t nh_hal_texture_create(int32_t, int32_t, uint32_t);
void nh_hal_texture_update(uint32_t, uint32_t);
void nh_hal_texture_destroy(uint32_t);
void nh_hal_texture_source(uint32_t handle, uint32_t pix, int32_t stride, int32_t psm, int32_t rx, int32_t ry, int32_t rw, int32_t rh,
                           uint32_t clut, int32_t cpsm);   /* P198 */
void nh_hal_begin_frame(int32_t, uint32_t);
void nh_hal_draw(int32_t, uint32_t, uint32_t, uint32_t);
void nh_hal_end_frame(uint32_t, uint32_t, uint32_t);

/* P155: audio import (wasm_host_audio.c) */
int32_t nh_snd_push(uint32_t pcm, uint32_t frames);
/* P190: pad import (wasm_host_pad.c) */
int32_t nh_pad_read(uint32_t out);
void nh_pad_rumble(uint32_t port, uint32_t small_on, uint32_t large);   /* P230: motors (wasm_host_pad.c) */
void nh_pad_report(const char *dir);          /* P208: pad.txt and sticks.txt of the session */

/* P160: player settings and reports (wasm_host_player.c) */
void nh_player_init(int *argc, char **argv);   /* takes the host's options out of argv; may exit */
int nh_player_mode(void);
int nh_reports_on(void);                       /* P208: PORT_NO_REPORTS not set */
uint32_t *nh_gpu_last_frame(int *w, int *h);   /* P208 (wasm_host_hal.c) */
void nh_present(uint32_t rgba, uint32_t w, uint32_t h);   /* import port_host_present */
void nh_cpu_present(const void *rgba, int w, int h);   /* P103 (wasm_host_hal.c): shows it when there is no GPU */
void nh_no_gpu_notice(void);                   /* P103: the game draws on the CPU; a dialog the first time */
void nh_no_window(void);                       /* P103: not even that window opened; a player run ends */
void nh_install_crash_handlers(void);
void nh_frame(uint32_t frame);                 /* import port_host_frame */
const char *nh_report(const char *kind, const char *message);
void nh_fail(const char *kind, const char *message, int code); /* report, dialog in player mode, exit(code) */
void nh_error_dialog(const char *message);    /* wasm_host_hal.c: an SDL message box when SDL3 is in */
void nh_hold_watchdog(int on);                 /* a quit dialog is open: the freeze watchdog waits */
void nh_quit(const char *why);                 /* logs why, exit(0) as when the window is closed */

#endif
