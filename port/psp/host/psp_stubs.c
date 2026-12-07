/* Minimal stubs for desktop-only hooks referenced by shared shims (P13). */
#include <stddef.h>
#include "psp_gpu_bridge.h"

const char *port_plugin_dispatch_file_open(const char *path) { return path; }
void *port_plugin_dispatch_hle_override(const char *name, unsigned addr) {
    (void)name;
    (void)addr;
    return NULL;
}
int port_gameplay_afs_path(int ptid, int fid, char *out, int n) {
    (void)ptid;
    (void)fid;
    (void)out;
    (void)n;
    return 0;
}
void *port_hal_gpu_create(int backend) {
    (void)backend;
    return NULL;
}

/* Skip software 640x448 rasterisation in headless fast boot (saves minutes in PPSSPP). */
#include <stdint.h>
__attribute__((weak)) int psp_prof_fine(void) { return 0; }
__attribute__((weak)) uint64_t psp_prof_now(void) { return 0; }
__attribute__((weak)) void psp_prof_add(int slot, const char *label, uint64_t us) {
    (void)slot; (void)label; (void)us;
}
extern int port_psp_fast_boot;
int __real_flps0F00(const void *p);
int __real_flps0D00(const void *p);
int __real_flps0600(const void *p);
int __real_flClear(int mode, unsigned argb);
void __real_port_draw_triangle(const void *v, const void *smp);
void __real_port_draw_triangle_x(const void *v, const void *smp, const unsigned char *fog, const void *ctx);
int __wrap_flps0F00(const void *p) {
    uint64_t t; int r;
    if (port_psp_fast_boot) return 1;
    if (!psp_prof_fine()) return __real_flps0F00(p);
    t = psp_prof_now(); r = __real_flps0F00(p);
    psp_prof_add(19, "  flps0F00", psp_prof_now() - t);
    return r;
}
int __wrap_flps0D00(const void *p) {
    uint64_t t; int r;
    if (port_psp_fast_boot) return 1;
    if (!psp_prof_fine()) return __real_flps0D00(p);
    t = psp_prof_now(); r = __real_flps0D00(p);
    psp_prof_add(20, "  flps0D00", psp_prof_now() - t);
    return r;
}
int __wrap_flps0600(const void *p) {
    uint64_t t; int r;
    if (port_psp_fast_boot) return 1;
    if (!psp_prof_fine()) return __real_flps0600(p);
    t = psp_prof_now(); r = __real_flps0600(p);
    psp_prof_add(21, "  flps0600", psp_prof_now() - t);
    return r;
}
int __wrap_flClear(int mode, unsigned argb) { return port_psp_fast_boot ? 1 : __real_flClear(mode, argb); }
void __wrap_port_draw_triangle(const void *v, const void *smp) {
    if (!port_psp_fast_boot && !psp_gpu_bridge_triangle(v, smp)) __real_port_draw_triangle(v, smp);
}
void __wrap_port_draw_triangle_x(const void *v, const void *smp, const unsigned char *fog, const void *ctx) {
    if (!port_psp_fast_boot) __real_port_draw_triangle_x(v, smp, fog, ctx);
}
