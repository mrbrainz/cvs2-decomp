/* PSP 59.94 Hz vblank pacer with frame-skip (clang o32).
 * Advances missed logic steps when render overruns, discarding overrun
 * render frames so fights hold 59.94 logic steps/s.
 * Supports QUIT_AFTER=N and PROFILE=1 environment options. */
#ifndef PSP_VBLANK_H
#define PSP_VBLANK_H

#include <stdint.h>

typedef struct PspVblankCallbacks {
    void (*update)(void *user, int is_last_step);
    void (*render)(void *user);
    void (*on_pause)(void *user, int paused);
    void *user;
} PspVblankCallbacks;

typedef struct PspVblankStats {
    float logic_fps;
    float render_fps;
    float update_ms;
    float render_ms;
    uint32_t total_steps;
    uint32_t total_renders;
    uint32_t dropped_render;
    uint32_t slowed;
} PspVblankStats;

void psp_vblank_init(void);
void psp_vblank_set_max_steps(int n);
void psp_vblank_set_frame_skip(int on);
void psp_vblank_set_fixed_step(int on);
void psp_vblank_set_quit_after(uint32_t steps);
void psp_vblank_request_quit(void);
int psp_vblank_quit_requested(void);
int psp_vblank_step_is_last(void);

/* Execute one vblank pacing cycle (may run 1..max_steps updates and <= 1 render). */
void psp_vblank_frame(const PspVblankCallbacks *cb);

/* Run the 59.94 Hz vblank loop until HOME exit, request_quit, or QUIT_AFTER. */
void psp_vblank_run(const PspVblankCallbacks *cb);

void psp_vblank_stats(PspVblankStats *out);

#endif
