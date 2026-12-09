/* P151: binds wasm_host.c to wasm2c's output (wabt; module name "boot"). A new import in the module shows up
   as an undefined symbol at link time. */
#include <stdio.h>
#include <stdlib.h>

#include "boot.h"
#include "wasm-rt-exceptions.h"
#include "wasm-rt-impl.h"
#include "wasm_host.h"

#ifdef _WIN32
#include <windows.h>
#endif

static w2c_boot m;

#ifdef _WIN32
/* P103: built with WASM_RT_SKIP_SIGNAL_RECOVERY. wabt's own handler turns every access violation in the process into
   a trap, also those that graphics drivers and overlays raise and handle themselves; this one takes only the main
   thread's accesses to the module's reserved memory (4 GiB index + 4 GiB offset). Others reach the crash report. */
static DWORD guest_thread;
static LONG WINAPI guest_fault(EXCEPTION_POINTERS *x) {
    const EXCEPTION_RECORD *r = x->ExceptionRecord;
    if (r->ExceptionCode == EXCEPTION_ACCESS_VIOLATION && GetCurrentThreadId() == guest_thread && m.w2c_memory.data &&
        (uint64_t)r->ExceptionInformation[1] - (uint64_t)(uintptr_t)m.w2c_memory.data < 0x200000000u)
        wasm_rt_trap(WASM_RT_TRAP_OOB);
    return EXCEPTION_CONTINUE_SEARCH;
}
#endif

void nh_instantiate(void) { wasm2c_boot_instantiate(&m, NULL, NULL); }
void nh_run_guarded(void (*body)(void)) {
    wasm_rt_trap_t trap;
    wasm_rt_init();
#ifdef _WIN32
    guest_thread = GetCurrentThreadId();
    AddVectoredExceptionHandler(1, guest_fault);
#endif
    trap = wasm_rt_impl_try();
    if (trap) {
        fprintf(stderr, "[host] wasm trap: %s\n", wasm_rt_strerror(trap));
        nh_fail("trap", wasm_rt_strerror(trap), 134);   /* P160 report */
    }
    body();
}
uint8_t *nh_mem(void) { return m.w2c_memory.data; }
uint64_t nh_mem_size(void) { return m.w2c_memory.size; }
int nh_mem_grow(uint64_t pages) { return (uint32_t)wasm_rt_grow_memory(&m.w2c_memory, pages) != UINT32_MAX; }
void nh_call_ctors(void) { w2c_boot_0x5F_wasm_call_ctors(&m); }
uint32_t nh_call_main(uint32_t argc, uint32_t argv) { return w2c_boot_0x5F_main_argc_argv(&m, argc, argv); }
void nh_call_funcs_on_exit(void) { w2c_boot_0x5F_funcs_on_exit(&m); }
void nh_stack_init(void) { w2c_boot_emscripten_stack_init(&m); }
uint32_t nh_stack_base(void) { return w2c_boot_emscripten_stack_get_base(&m); }
uint32_t nh_stack_end(void) { return w2c_boot_emscripten_stack_get_end(&m); }
void nh_set_stack_limits(uint32_t base, uint32_t end) { w2c_boot_0x5F_set_stack_limits(&m, base, end); }
uint32_t nh_stack_alloc(uint32_t size) { return w2c_boot_0x5Femscripten_stack_alloc(&m, size); }

void w2c_env_exit(struct w2c_env *i, u32 a0) { (void)i; nh_exit(a0); }
void w2c_wasi__snapshot__preview1_proc_exit(struct w2c_wasi__snapshot__preview1 *i, u32 a0) { (void)i; nh_proc_exit(a0); }
void w2c_env_0x5Fabort_js(struct w2c_env *i) { (void)i; nh_abort(); }
u32 w2c_wasi__snapshot__preview1_clock_time_get(struct w2c_wasi__snapshot__preview1 *i, u32 a0, u64 a1, u32 a2) { (void)i; return nh_clock_time_get(a0, a1, a2); }
u32 w2c_wasi__snapshot__preview1_fd_close(struct w2c_wasi__snapshot__preview1 *i, u32 a0) { (void)i; return nh_fd_close(a0); }
u32 w2c_env_0x5F_syscall_openat(struct w2c_env *i, u32 a0, u32 a1, u32 a2, u32 a3) { (void)i; return nh_openat(a0, a1, a2, a3); }
u32 w2c_env_0x5F_syscall_fcntl64(struct w2c_env *i, u32 a0, u32 a1, u32 a2) { (void)i; return nh_fcntl(a0, a1, a2); }
u32 w2c_env_0x5F_syscall_ioctl(struct w2c_env *i, u32 a0, u32 a1, u32 a2) { (void)i; return nh_ioctl(a0, a1, a2); }
u32 w2c_wasi__snapshot__preview1_fd_write(struct w2c_wasi__snapshot__preview1 *i, u32 a0, u32 a1, u32 a2, u32 a3) { (void)i; return nh_fd_write(a0, a1, a2, a3); }
u32 w2c_wasi__snapshot__preview1_fd_read(struct w2c_wasi__snapshot__preview1 *i, u32 a0, u32 a1, u32 a2, u32 a3) { (void)i; return nh_fd_read(a0, a1, a2, a3); }
u32 w2c_wasi__snapshot__preview1_fd_sync(struct w2c_wasi__snapshot__preview1 *i, u32 a0) { (void)i; return nh_fd_sync(a0); }
u32 w2c_wasi__snapshot__preview1_environ_sizes_get(struct w2c_wasi__snapshot__preview1 *i, u32 a0, u32 a1) { (void)i; return nh_environ_sizes_get(a0, a1); }
u32 w2c_wasi__snapshot__preview1_environ_get(struct w2c_wasi__snapshot__preview1 *i, u32 a0, u32 a1) { (void)i; return nh_environ_get(a0, a1); }
void w2c_env_port_host_sleep(struct w2c_env *i, f64 a0) { (void)i; nh_sleep_ms(a0); }
f64 w2c_env_emscripten_date_now(struct w2c_env *i) { (void)i; return nh_date_now(); }
u32 w2c_wasi__snapshot__preview1_fd_fdstat_get(struct w2c_wasi__snapshot__preview1 *i, u32 a0, u32 a1) { (void)i; return nh_fd_fdstat_get(a0, a1); }
f64 w2c_env_emscripten_get_now(struct w2c_env *i) { (void)i; return nh_get_now(); }
u32 w2c_wasi__snapshot__preview1_fd_seek(struct w2c_wasi__snapshot__preview1 *i, u32 a0, u64 a1, u32 a2, u32 a3) { (void)i; return nh_fd_seek(a0, a1, a2, a3); }
u32 w2c_env_0x5F_syscall_mkdirat(struct w2c_env *i, u32 a0, u32 a1, u32 a2) { (void)i; return nh_mkdirat(a0, a1, a2); }
void w2c_env_0x5Ftzset_js(struct w2c_env *i, u32 a0, u32 a1, u32 a2, u32 a3) { (void)i; nh_tzset(a0, a1, a2, a3); }
u32 w2c_env_0x5Flocaltime_js(struct w2c_env *i, u64 a0, u32 a1) { (void)i; return nh_localtime(a0, a1); }
u32 w2c_env_0x5F_syscall_getdents64(struct w2c_env *i, u32 a0, u32 a1, u32 a2) { (void)i; return nh_getdents(a0, a1, a2); }
u32 w2c_env_0x5F_syscall_unlinkat(struct w2c_env *i, u32 a0, u32 a1, u32 a2) { (void)i; return nh_unlinkat(a0, a1, a2); }
u32 w2c_env_0x5F_syscall_renameat(struct w2c_env *i, u32 a0, u32 a1, u32 a2, u32 a3) { (void)i; return nh_renameat(a0, a1, a2, a3); }
u32 w2c_env_0x5F_syscall_rmdir(struct w2c_env *i, u32 a0) { (void)i; return nh_rmdir(a0); }
u32 w2c_env_0x5F_syscall_fstat64(struct w2c_env *i, u32 a0, u32 a1) { (void)i; return nh_fstat(a0, a1); }
u32 w2c_env_0x5F_syscall_stat64(struct w2c_env *i, u32 a0, u32 a1) { (void)i; return nh_stat(a0, a1); }
u32 w2c_env_0x5F_syscall_newfstatat(struct w2c_env *i, u32 a0, u32 a1, u32 a2, u32 a3) { (void)i; return nh_fstatat(a0, a1, a2, a3); }
u32 w2c_env_0x5F_syscall_lstat64(struct w2c_env *i, u32 a0, u32 a1) { (void)i; return nh_lstat(a0, a1); }
u32 w2c_env_emscripten_resize_heap(struct w2c_env *i, u32 a0) { (void)i; return nh_resize_heap(a0); }
void w2c_env_0x5F_handle_stack_overflow(struct w2c_env *i, u32 a0) { (void)i; nh_stack_overflow(a0); }
/* P155: audio import */
u32 w2c_env_port_snd_host_push(struct w2c_env *i, u32 p, u32 n) { (void)i; return (u32)nh_snd_push(p, n); }
/* P160: frame import (reports) */
void w2c_env_port_host_frame(struct w2c_env *i, u32 f) { (void)i; nh_frame(f); }
void w2c_env_port_host_present(struct w2c_env *i, u32 p, u32 w, u32 h) { (void)i; nh_present(p, w, h); }   /* P208 */
/* P190: pad import */
u32 w2c_env_port_pad_host_read(struct w2c_env *i, u32 p) { (void)i; return (u32)nh_pad_read(p); }
void w2c_env_port_pad_host_rumble(struct w2c_env *i, u32 p, u32 s, u32 l) { (void)i; nh_pad_rumble(p, s, l); }
/* P165: renderer HAL imports */
u32 w2c_env_port_hal_host_create(struct w2c_env *i, u32 w, u32 h, f32 s, f32 sy, u32 hl) { (void)i; return nh_hal_create((int32_t)w, (int32_t)h, s, sy, (int32_t)hl); }
void w2c_env_port_hal_host_destroy(struct w2c_env *i) { (void)i; nh_hal_destroy(); }
u32 w2c_env_port_hal_host_texture_create(struct w2c_env *i, u32 w, u32 h, u32 p) { (void)i; return nh_hal_texture_create((int32_t)w, (int32_t)h, p); }
void w2c_env_port_hal_host_texture_update(struct w2c_env *i, u32 t, u32 p) { (void)i; nh_hal_texture_update(t, p); }
void w2c_env_port_hal_host_texture_destroy(struct w2c_env *i, u32 t) { (void)i; nh_hal_texture_destroy(t); }
void w2c_env_port_hal_host_texture_source(struct w2c_env *i, u32 t, u32 p, u32 s, u32 m, u32 x, u32 y, u32 w, u32 h, u32 c, u32 cm) {
    (void)i; nh_hal_texture_source(t, p, (int32_t)s, (int32_t)m, (int32_t)x, (int32_t)y, (int32_t)w, (int32_t)h, c, (int32_t)cm);
}
void w2c_env_port_hal_host_begin_frame(struct w2c_env *i, u32 c, u32 r) { (void)i; nh_hal_begin_frame((int32_t)c, r); }
void w2c_env_port_hal_host_draw(struct w2c_env *i, u32 pr, u32 st, u32 v, u32 n) { (void)i; nh_hal_draw((int32_t)pr, st, v, n); }
u32 w2c_env_port_hal_host_video(struct w2c_env *i, u32 op, u32 v) { (void)i; return (u32)nh_hal_video((int32_t)op, (int32_t)v); }
void w2c_env_port_hal_host_end_frame(struct w2c_env *i, u32 o, u32 w, u32 h) { (void)i; nh_hal_end_frame(o, w, h); }
