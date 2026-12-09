/* P151: binds wasm_host.c to w2c2's output (input file boot_slice.wasm). */
#include <stdio.h>
#include <stdlib.h>

#include "boot.h"
#include "wasm_host.h"

#define EXPORT(n) m10_bootX5FsliceExport##n
static m10_bootX5FsliceInstance m;

void trap(Trap t) {
    fprintf(stderr, "[host] wasm trap: %s\n", trapDescription(t));
    nh_fail("trap", trapDescription(t), 134);   /* P160 report */
}
void nh_instantiate(void) { m10_bootX5FsliceInstantiate(&m, NULL); }
void nh_run_guarded(void (*body)(void)) { body(); }
uint8_t *nh_mem(void) { return m.m0->data; }
uint64_t nh_mem_size(void) { return m.m0->size; }
int nh_mem_grow(uint64_t pages) { return wasmMemoryGrow(m.m0, (U32)pages) != (U32)-1; }
void nh_call_ctors(void) { EXPORT(17_X5FX5FwasmX5FcallX5Fctors)(&m); }
uint32_t nh_call_main(uint32_t argc, uint32_t argv) { return EXPORT(16_X5FX5FmainX5FargcX5Fargv)(&m, argc, argv); }
void nh_call_funcs_on_exit(void) { EXPORT(15_X5FX5FfuncsX5FonX5Fexit)(&m); }
void nh_stack_init(void) { EXPORT(21_emscriptenX5FstackX5Finit)(&m); }
uint32_t nh_stack_base(void) { return EXPORT(25_emscriptenX5FstackX5FgetX5Fbase)(&m); }
uint32_t nh_stack_end(void) { return EXPORT(24_emscriptenX5FstackX5FgetX5Fend)(&m); }
void nh_set_stack_limits(uint32_t base, uint32_t end) { EXPORT(18_X5FX5FsetX5FstackX5Flimits)(&m, base, end); }
uint32_t nh_stack_alloc(uint32_t size) { return EXPORT(23_X5FemscriptenX5FstackX5Falloc)(&m, size); }

void i3_env4_exit(wasmModuleInstance *i, U32 a0) { (void)i; nh_exit(a0); }
void i22_wasiX5FsnapshotX5Fpreview19_procX5Fexit(wasmModuleInstance *i, U32 a0) { (void)i; nh_proc_exit(a0); }
void i3_env9_X5FabortX5Fjs(wasmModuleInstance *i) { (void)i; nh_abort(); }
U32 i22_wasiX5FsnapshotX5Fpreview114_clockX5FtimeX5Fget(wasmModuleInstance *i, U32 a0, U64 a1, U32 a2) { (void)i; return nh_clock_time_get(a0, a1, a2); }
U32 i22_wasiX5FsnapshotX5Fpreview18_fdX5Fclose(wasmModuleInstance *i, U32 a0) { (void)i; return nh_fd_close(a0); }
U32 i3_env16_X5FX5FsyscallX5Fopenat(wasmModuleInstance *i, U32 a0, U32 a1, U32 a2, U32 a3) { (void)i; return nh_openat(a0, a1, a2, a3); }
U32 i3_env17_X5FX5FsyscallX5Ffcntl64(wasmModuleInstance *i, U32 a0, U32 a1, U32 a2) { (void)i; return nh_fcntl(a0, a1, a2); }
U32 i3_env15_X5FX5FsyscallX5Fioctl(wasmModuleInstance *i, U32 a0, U32 a1, U32 a2) { (void)i; return nh_ioctl(a0, a1, a2); }
U32 i22_wasiX5FsnapshotX5Fpreview18_fdX5Fwrite(wasmModuleInstance *i, U32 a0, U32 a1, U32 a2, U32 a3) { (void)i; return nh_fd_write(a0, a1, a2, a3); }
U32 i22_wasiX5FsnapshotX5Fpreview17_fdX5Fread(wasmModuleInstance *i, U32 a0, U32 a1, U32 a2, U32 a3) { (void)i; return nh_fd_read(a0, a1, a2, a3); }
U32 i22_wasiX5FsnapshotX5Fpreview17_fdX5Fsync(wasmModuleInstance *i, U32 a0) { (void)i; return nh_fd_sync(a0); }
U32 i22_wasiX5FsnapshotX5Fpreview117_environX5FsizesX5Fget(wasmModuleInstance *i, U32 a0, U32 a1) { (void)i; return nh_environ_sizes_get(a0, a1); }
U32 i22_wasiX5FsnapshotX5Fpreview111_environX5Fget(wasmModuleInstance *i, U32 a0, U32 a1) { (void)i; return nh_environ_get(a0, a1); }
void i3_env15_portX5FhostX5Fsleep(wasmModuleInstance *i, F64 a0) { (void)i; nh_sleep_ms(a0); }
F64 i3_env19_emscriptenX5FdateX5Fnow(wasmModuleInstance *i) { (void)i; return nh_date_now(); }
U32 i22_wasiX5FsnapshotX5Fpreview113_fdX5FfdstatX5Fget(wasmModuleInstance *i, U32 a0, U32 a1) { (void)i; return nh_fd_fdstat_get(a0, a1); }
F64 i3_env18_emscriptenX5FgetX5Fnow(wasmModuleInstance *i) { (void)i; return nh_get_now(); }
U32 i22_wasiX5FsnapshotX5Fpreview17_fdX5Fseek(wasmModuleInstance *i, U32 a0, U64 a1, U32 a2, U32 a3) { (void)i; return nh_fd_seek(a0, a1, a2, a3); }
U32 i3_env17_X5FX5FsyscallX5Fmkdirat(wasmModuleInstance *i, U32 a0, U32 a1, U32 a2) { (void)i; return nh_mkdirat(a0, a1, a2); }
void i3_env9_X5FtzsetX5Fjs(wasmModuleInstance *i, U32 a0, U32 a1, U32 a2, U32 a3) { (void)i; nh_tzset(a0, a1, a2, a3); }
U32 i3_env13_X5FlocaltimeX5Fjs(wasmModuleInstance *i, U64 a0, U32 a1) { (void)i; return nh_localtime(a0, a1); }
U32 i3_env20_X5FX5FsyscallX5Fgetdents64(wasmModuleInstance *i, U32 a0, U32 a1, U32 a2) { (void)i; return nh_getdents(a0, a1, a2); }
U32 i3_env18_X5FX5FsyscallX5Funlinkat(wasmModuleInstance *i, U32 a0, U32 a1, U32 a2) { (void)i; return nh_unlinkat(a0, a1, a2); }
U32 i3_env18_X5FX5FsyscallX5Frenameat(wasmModuleInstance *i, U32 a0, U32 a1, U32 a2, U32 a3) { (void)i; return nh_renameat(a0, a1, a2, a3); }
U32 i3_env15_X5FX5FsyscallX5Frmdir(wasmModuleInstance *i, U32 a0) { (void)i; return nh_rmdir(a0); }
U32 i3_env17_X5FX5FsyscallX5Ffstat64(wasmModuleInstance *i, U32 a0, U32 a1) { (void)i; return nh_fstat(a0, a1); }
U32 i3_env16_X5FX5FsyscallX5Fstat64(wasmModuleInstance *i, U32 a0, U32 a1) { (void)i; return nh_stat(a0, a1); }
U32 i3_env20_X5FX5FsyscallX5Fnewfstatat(wasmModuleInstance *i, U32 a0, U32 a1, U32 a2, U32 a3) { (void)i; return nh_fstatat(a0, a1, a2, a3); }
U32 i3_env17_X5FX5FsyscallX5Flstat64(wasmModuleInstance *i, U32 a0, U32 a1) { (void)i; return nh_lstat(a0, a1); }
U32 i3_env22_emscriptenX5FresizeX5Fheap(wasmModuleInstance *i, U32 a0) { (void)i; return nh_resize_heap(a0); }
void i3_env23_X5FX5FhandleX5FstackX5Foverflow(wasmModuleInstance *i, U32 a0) { (void)i; nh_stack_overflow(a0); }
/* P165: renderer HAL imports */
/* P155: audio import */
U32 i3_env18_portX5FsndX5FhostX5Fpush(wasmModuleInstance *i, U32 p, U32 n) { (void)i; return (U32)nh_snd_push(p, n); }
/* P160: frame import (reports) */
void i3_env15_portX5FhostX5Fframe(wasmModuleInstance *i, U32 f) { (void)i; nh_frame(f); }
void i3_env17_portX5FhostX5Fpresent(wasmModuleInstance *i, U32 p, U32 w, U32 h) { (void)i; nh_present(p, w, h); }   /* P208 */
/* P190: pad import */
U32 i3_env18_portX5FpadX5FhostX5Fread(wasmModuleInstance *i, U32 p) { (void)i; return (U32)nh_pad_read(p); }
void i3_env20_portX5FpadX5FhostX5Frumble(wasmModuleInstance *i, U32 p, U32 s, U32 l) { (void)i; nh_pad_rumble(p, s, l); }
U32 i3_env20_portX5FhalX5FhostX5Fcreate(wasmModuleInstance *i, U32 w, U32 h, F32 s, F32 sy, U32 hl) { (void)i; return nh_hal_create((int32_t)w, (int32_t)h, s, sy, (int32_t)hl); }
void i3_env21_portX5FhalX5FhostX5Fdestroy(wasmModuleInstance *i) { (void)i; nh_hal_destroy(); }
U32 i3_env28_portX5FhalX5FhostX5FtextureX5Fcreate(wasmModuleInstance *i, U32 w, U32 h, U32 p) { (void)i; return nh_hal_texture_create((int32_t)w, (int32_t)h, p); }
void i3_env28_portX5FhalX5FhostX5FtextureX5Fupdate(wasmModuleInstance *i, U32 t, U32 p) { (void)i; nh_hal_texture_update(t, p); }
void i3_env29_portX5FhalX5FhostX5FtextureX5Fdestroy(wasmModuleInstance *i, U32 t) { (void)i; nh_hal_texture_destroy(t); }
void i3_env28_portX5FhalX5FhostX5FtextureX5Fsource(wasmModuleInstance *i, U32 t, U32 p, U32 s, U32 m, U32 x, U32 y, U32 w, U32 h, U32 c, U32 cm) {
    (void)i; nh_hal_texture_source(t, p, (int32_t)s, (int32_t)m, (int32_t)x, (int32_t)y, (int32_t)w, (int32_t)h, c, (int32_t)cm);
}
void i3_env25_portX5FhalX5FhostX5FbeginX5Fframe(wasmModuleInstance *i, U32 c, U32 r) { (void)i; nh_hal_begin_frame((int32_t)c, r); }
void i3_env18_portX5FhalX5FhostX5Fdraw(wasmModuleInstance *i, U32 pr, U32 st, U32 v, U32 n) { (void)i; nh_hal_draw((int32_t)pr, st, v, n); }
U32 i3_env19_portX5FhalX5FhostX5Fvideo(wasmModuleInstance *i, U32 op, U32 v) { (void)i; return (U32)nh_hal_video((int32_t)op, (int32_t)v); }
void i3_env23_portX5FhalX5FhostX5FendX5Fframe(wasmModuleInstance *i, U32 o, U32 w, U32 h) { (void)i; nh_hal_end_frame(o, w, h); }
