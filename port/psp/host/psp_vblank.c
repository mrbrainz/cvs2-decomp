/* PSP 59.94 Hz vblank pacer with frame-skip (compiled with clang, o32). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "psp_platform.h"
#include "psp_vblank.h"

/* Optional logger from psp_entry.c (EABI32, 1 pointer arg). */
__attribute__((weak)) void psp_log(const char *s) { (void)s; }

static struct {
    int quit;
    int paused;
    int fixed_step;
    int frame_skip;
    int max_steps;
    int last_step;
    int profile;
    uint32_t quit_after;
    unsigned int last_vcount;
    unsigned int sec_vcount;
    uint32_t sec_steps;
    uint32_t sec_renders;
    uint32_t sec_dropped;
    uint64_t upd_us;
    uint64_t ren_us;
    uint32_t upd_n;
    uint32_t ren_n;
    PspVblankStats stats;
} V = {
    .frame_skip = 1,
    .max_steps = 8,
    .last_step = 1
};

void psp_vblank_init(void) {
    const char *e;
    memset(&V, 0, sizeof V);
    V.frame_skip = 1;
    V.max_steps = 8;
    V.last_step = 1;

    e = getenv("QUIT_AFTER");
    if (e && *e)
        V.quit_after = (uint32_t)strtoul(e, NULL, 10);

    e = getenv("PROFILE");
    V.profile = (e && *e && *e != '0') ? 1 : 0;

    V.last_vcount = psp_plat_vcount();
    V.sec_vcount = V.last_vcount;
}

void psp_vblank_set_max_steps(int n) {
    V.max_steps = n < 1 ? 1 : (n > 8 ? 8 : n);
}

void psp_vblank_set_frame_skip(int on) { V.frame_skip = on != 0; }
void psp_vblank_set_fixed_step(int on) { V.fixed_step = on != 0; }
void psp_vblank_set_quit_after(uint32_t steps) { V.quit_after = steps; }
void psp_vblank_request_quit(void) { V.quit = 1; }
int psp_vblank_step_is_last(void) { return V.last_step; }

int psp_vblank_quit_requested(void) {
    if (V.quit || psp_plat_exit_requested())
        return 1;
    if (V.quit_after > 0 && V.stats.total_steps >= V.quit_after)
        return 1;
    return 0;
}

static char *append_str(char *p, char *end, const char *s) {
    while (*s && p < end) *p++ = *s++;
    return p;
}

static char *append_u32(char *p, char *end, uint32_t v, int min_digits) {
    char tmp[12];
    int n = 0;
    do {
        tmp[n++] = (char)('0' + (v % 10u));
        v /= 10u;
    } while (v > 0 || n < min_digits);
    while (n > 0 && p < end) *p++ = tmp[--n];
    return p;
}

static char *append_fp2(char *p, char *end, float f) {
    uint32_t x100 = (f <= 0.0f) ? 0u : (uint32_t)(f * 100.0f + 0.5f);
    p = append_u32(p, end, x100 / 100u, 1);
    if (p < end) *p++ = '.';
    return append_u32(p, end, x100 % 100u, 2);
}

static void stats_tick(unsigned int vc) {
    unsigned int n = vc - V.sec_vcount;
    if (n < 60u)
        return;
    V.stats.logic_fps = (float)V.sec_steps * 59.94f / (float)n;
    V.stats.render_fps = (float)V.sec_renders * 59.94f / (float)n;
    V.stats.update_ms = V.upd_n ? (float)V.upd_us / (float)V.upd_n / 1000.0f : 0.0f;
    V.stats.render_ms = V.ren_n ? (float)V.ren_us / (float)V.ren_n / 1000.0f : 0.0f;
    if (V.profile) {
        char line[192];
        char *p = line, *end = line + sizeof line - 1;
        p = append_str(p, end, "[vblank] logic=");
        p = append_fp2(p, end, V.stats.logic_fps);
        p = append_str(p, end, " fps render=");
        p = append_fp2(p, end, V.stats.render_fps);
        p = append_str(p, end, " fps drop=");
        p = append_u32(p, end, V.stats.dropped_render, 1);
        p = append_str(p, end, " slow=");
        p = append_u32(p, end, V.stats.slowed, 1);
        p = append_str(p, end, " upd=");
        p = append_fp2(p, end, V.stats.update_ms);
        p = append_str(p, end, "ms ren=");
        p = append_fp2(p, end, V.stats.render_ms);
        p = append_str(p, end, "ms\n");
        *p = 0;
        psp_log(line);
    }
    V.sec_vcount = vc;
    V.sec_steps = 0;
    V.sec_renders = 0;
    V.sec_dropped = 0;
    V.upd_us = 0;
    V.ren_us = 0;
    V.upd_n = 0;
    V.ren_n = 0;
}

void psp_vblank_frame(const PspVblankCallbacks *cb) {
    unsigned int vc = psp_plat_vcount();
    int paused = psp_plat_suspended();
    int due, i;
    uint64_t t0 = 0, t1 = 0;

    if (paused != V.paused) {
        V.paused = paused;
        if (cb && cb->on_pause)
            cb->on_pause(cb->user, paused);
        V.last_vcount = vc;
    }
    if (paused)
        return;

    due = V.fixed_step ? 1 : (int)(vc - V.last_vcount);
    if (due < 1)
        due = 1;
    if (due > V.max_steps) {
        V.stats.slowed += (uint32_t)(due - V.max_steps);
        due = V.max_steps;
    }
    V.last_vcount = vc;

    if (V.quit_after > 0) {
        uint32_t rem = V.quit_after - V.stats.total_steps;
        if ((uint32_t)due > rem)
            due = (int)rem;
    }

    for (i = 0; i < due; i++) {
        V.last_step = (i == due - 1) || !V.frame_skip;
        psp_plat_system_time_us(&t0);
        if (cb && cb->update)
            cb->update(cb->user, V.last_step);
        psp_plat_system_time_us(&t1);
        V.upd_us += t1 - t0;
        V.upd_n++;
        V.stats.total_steps++;
        V.sec_steps++;
        if (!V.last_step) {
            V.stats.dropped_render++;
            V.sec_dropped++;
        }
    }

    if (due > 0 && cb && cb->render) {
        psp_plat_system_time_us(&t0);
        cb->render(cb->user);
        psp_plat_system_time_us(&t1);
        V.ren_us += t1 - t0;
        V.ren_n++;
        V.stats.total_renders++;
        V.sec_renders++;
    }

    stats_tick(vc);
}

void psp_vblank_run(const PspVblankCallbacks *cb) {
    V.last_vcount = psp_plat_vcount();
    V.sec_vcount = V.last_vcount;
    while (!psp_vblank_quit_requested()) {
        psp_vblank_frame(cb);
        if (psp_vblank_quit_requested())
            break;
        psp_plat_wait_vblank();
    }
}

void psp_vblank_stats(PspVblankStats *out) {
    if (out) *out = V.stats;
}
