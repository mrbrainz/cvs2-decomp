/* Minimal stubs for desktop-only hooks referenced by shared shims (P13). */
#include <stddef.h>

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
extern int port_psp_fast_boot;
int __real_flps0F00(const void *p);
int __real_flps0D00(const void *p);
int __real_flps0600(const void *p);
int __real_flClear(int mode, unsigned argb);
void __real_port_draw_triangle(const void *v, const void *smp);
void __real_port_draw_triangle_x(const void *v, const void *smp, const unsigned char *fog, const void *ctx);
int __wrap_flps0F00(const void *p) { return port_psp_fast_boot ? 1 : __real_flps0F00(p); }
int __wrap_flps0D00(const void *p) { return port_psp_fast_boot ? 1 : __real_flps0D00(p); }
int __wrap_flps0600(const void *p) { return port_psp_fast_boot ? 1 : __real_flps0600(p); }
int __wrap_flClear(int mode, unsigned argb) { return port_psp_fast_boot ? 1 : __real_flClear(mode, argb); }
void __wrap_port_draw_triangle(const void *v, const void *smp) {
    if (!port_psp_fast_boot) __real_port_draw_triangle(v, smp);
}
void __wrap_port_draw_triangle_x(const void *v, const void *smp, const unsigned char *fog, const void *ctx) {
    if (!port_psp_fast_boot) __real_port_draw_triangle_x(v, smp, fog, ctx);
}
