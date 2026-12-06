/* PSP savedata UI & slot-mapping bridge (clang o32, P178). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "psp_saveui.h"
#include "psp_save.h"
#include "psp_tex_ge.h"
#include "psp_gu_2d.h"
#include "psp_gu_shim.h"

static int ui_open;

int psp_saveui_map_slot(const char *ps2_name, char *out_slot, size_t slot_cap,
                        char *out_psp_id, size_t id_cap)
{
    const char *p = ps2_name;
    const char *slash;
    size_t len;
    char slot[16];

    if (!p || !p[0]) return -1;
    while (*p == '/') p++;

    /* Allow "/BASLUS-20246SYS/..." by taking the first path component. */
    slash = strchr(p, '/');
    len = slash ? (size_t)(slash - p) : strlen(p);

    if (len == 15 && strncmp(p, "BASLUS-20246SYS", 15) == 0) {
        snprintf(slot, sizeof slot, "SYS");
    } else if (len == 15 && strncmp(p, "BASLUS-20246RD", 14) == 0 &&
               p[14] >= '0' && p[14] <= '9') {
        snprintf(slot, sizeof slot, "RD%c", p[14]);
    } else {
        return -1;
    }

    if (out_slot && slot_cap > 0) {
        snprintf(out_slot, slot_cap, "%s", slot);
    }
    if (out_psp_id && id_cap > 0) {
        snprintf(out_psp_id, id_cap, "%s%s", PSP_SAVE_GAME_NAME, slot);
    }
    return 0;
}

int psp_saveui_autoload(const char *ps2_slot, void *buf, unsigned cap, unsigned *out_size)
{
    char slot[16];
    if (psp_saveui_map_slot(ps2_slot, slot, sizeof slot, NULL, 0) != 0) return -1;
    return psp_save_load(slot, buf, cap, out_size);
}

int psp_saveui_autosave(const char *ps2_slot, const void *buf, unsigned size)
{
    char slot[16];
    if (psp_saveui_map_slot(ps2_slot, slot, sizeof slot, NULL, 0) != 0) return -1;
    return psp_save_store(slot, buf, size);
}

int psp_saveui_delete(const char *ps2_slot)
{
    char slot[16];
    if (psp_saveui_map_slot(ps2_slot, slot, sizeof slot, NULL, 0) != 0) return -1;
    return psp_save_delete(slot);
}

int psp_saveui_boot_autoload(void *buf, unsigned cap, unsigned *out_size)
{
    const char *no_save = getenv("CVS2_NO_SAVEDATA");
    if (no_save && no_save[0] && no_save[0] != '0') {
        if (out_size) *out_size = 0;
        return 1;
    }
    return psp_saveui_autoload(PSP_SAVEUI_SYS_PS2, buf, cap, out_size);
}

int psp_saveui_dialog_start(int mode, const char *ps2_slot, void *buf, unsigned size)
{
    char slot[16];
    int r;
    if (ui_open) return -1;
    if (psp_saveui_map_slot(ps2_slot, slot, sizeof slot, NULL, 0) != 0) return -1;

    /* Pause/drop EDRAM texture caches before the utility dialog takes VRAM. */
    psp_tex_ge_frame_end(1);

    r = psp_save_dialog_start(mode, slot, buf, size);
    if (r != 0) return r;
    ui_open = 1;
    return 0;
}

int psp_saveui_active(void)
{
    return ui_open;
}

int psp_saveui_frame(void)
{
    if (!ui_open) return 0;
    psp_tex_ge_frame_end(1);
    ui_open = psp_save_dialog_frame();
    return ui_open;
}

int psp_saveui_frame_pump(void)
{
    int still_open;
    if (!ui_open) return 0;
    psp_gu_2d_begin_frame();
    psp_gu_2d_clear(1, 0xFF101020u);
    psp_gu_finish();
    psp_gu_sync(0, 0);
    still_open = psp_saveui_frame();
    psp_gu_swap_buffers();
    return still_open;
}

int psp_saveui_dialog_result(unsigned *out_size, char *out_ps2_slot, size_t slot_cap)
{
    int r = psp_save_dialog_result(out_size);
    if (out_ps2_slot && slot_cap > 0) {
        const char *sel = psp_save_dialog_selected_name();
        if (sel && sel[0]) {
            snprintf(out_ps2_slot, slot_cap, "BASLUS-20246%s", sel);
        } else {
            out_ps2_slot[0] = '\0';
        }
    }
    return r;
}
