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
int port_gpu_active(void) { return 0; }

/* Skip heavy ADX/VAG PCM decodes in headless P13 boot (streaming audio is P21). */
int __wrap_sdStreamStartN(int n) { (void)n; return 0; }
void __wrap_sdInitN(void) {}
void __wrap_sdPlVoiceLoadN(void) {}
void __wrap_sdStVoiceLoadN(void) {}
void __wrap_sdDemoVoiceLoadN(int n) { (void)n; }
void __wrap_sdSelVoiceLoadN(void) {}
void __wrap_sdContVoiceLoadN(void) {}
void __wrap_sdOpenVoiceLoadN(void) {}

/* Skip software 640x448 rasterisation in headless fast boot (saves minutes in PPSSPP). */
extern int port_psp_fast_boot;
int __real_flps0F00(const void *p);
int __real_flps0D00(const void *p);
int __real_flps0600(const void *p);
int __real_flClear(int mode, unsigned argb);
int __real_flExecuteClay(unsigned h);
extern unsigned flMATRIXFLAG;
int __wrap_flps0F00(const void *p) { return port_psp_fast_boot ? 1 : __real_flps0F00(p); }
int __wrap_flps0D00(const void *p) { return port_psp_fast_boot ? 1 : __real_flps0D00(p); }
int __wrap_flps0600(const void *p) { return port_psp_fast_boot ? 1 : __real_flps0600(p); }
int __wrap_flClear(int mode, unsigned argb) { return port_psp_fast_boot ? 1 : __real_flClear(mode, argb); }
int __wrap_flExecuteClay(unsigned h) {
    if (port_psp_fast_boot) { flMATRIXFLAG = 0; return 1; }
    return __real_flExecuteClay(h);
}
