/* PSP hardware sleep/wake lifecycle (clang o32, P180).
 *
 * Polled once per frame in live mode via psp_power_tick(). Quiesces audio and
 * GE 2D state on PSP_POWER_CB_SUSPENDING / sleep request, and invalidates the
 * EDRAM texture/CLUT cache and restores audio on resume.
 */
#include "psp_power.h"

#include "psp_audio_hw.h"
#include "psp_disc.h"
#include "psp_gu_2d.h"
#include "psp_gu_mesh.h"
#include "psp_platform.h"
#include "psp_tex_ge.h"
#include "psp_vol.h"

static int psp_power_sleeping;
static int psp_power_was_paused;

void psp_power_edram_lost(void) {
    psp_gu_2d_sync_midframe();
    psp_tex_ge_invalidate_all();
    psp_gu_mesh_shutdown();
    psp_gu_mesh_init();
}

void psp_power_tick(void) {
    int sleep_asked = psp_plat_sleep_asked();
    int suspended = psp_plat_suspended();
    int woke = psp_plat_woke();

    if ((sleep_asked || suspended) && !woke) {
        if (!psp_power_sleeping) {
            psp_power_was_paused = psp_audio_hw_is_paused();
            psp_power_sleeping = 1;
            psp_vol_sleep();   /* P233: the kernel will not sleep while the volatile memory is held */
            psp_audio_hw_pause(1);
            psp_gu_2d_flush();
        }
    }

    if (woke) {
        unsigned char b;
        (void)psp_disc_read_at(0, &b, 1);   /* returns once the memory stick is back and the image open again */
        psp_power_edram_lost();   /* it may not survive */
        if (psp_power_sleeping && !psp_power_was_paused)
            psp_audio_hw_pause(0);
        psp_power_sleeping = 0;
        psp_power_was_paused = 0;
    }
    psp_vol_tick(woke);
}
