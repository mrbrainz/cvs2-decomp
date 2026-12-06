/* o32 verification suite for P178 (psp_save + psp_saveui). */
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "psp_save.h"
#include "psp_saveui.h"
#include "psp_tex_ge.h"
#include "psp_gu_2d.h"

unsigned port_tex_epoch = 1;

void savetest_report(const char *name, int pass, int d1, int d2);

static uint8_t wr_buf[PSP_SAVE_SYS_BYTES] __attribute__((aligned(64)));
static uint8_t rd_buf[PSP_SAVE_SYS_BYTES] __attribute__((aligned(64)));

static void fill_pattern(uint8_t *dst, unsigned n, uint8_t seed)
{
    unsigned i;
    for (i = 0; i < n; i++) {
        dst[i] = (uint8_t)((i * 37u + seed) & 0xFFu);
    }
}

static int verify_roundtrip(const char *ps2_slot, unsigned size, uint8_t seed)
{
    unsigned got = 0;
    int r_save, r_load, cmp;

    fill_pattern(wr_buf, size, seed);
    memset(rd_buf, 0, sizeof rd_buf);

    r_save = psp_saveui_autosave(ps2_slot, wr_buf, size);
    if (r_save != 0) {
        savetest_report(ps2_slot, 0, r_save, -1);
        return 1;
    }

    r_load = psp_saveui_autoload(ps2_slot, rd_buf, size, &got);
    cmp = (r_load == 0 && got == size && memcmp(wr_buf, rd_buf, size) == 0);
    savetest_report(ps2_slot, cmp, r_load, (int)got);
    return cmp ? 0 : 1;
}

int savetest_run_o32(void)
{
    int fails = 0;
    int i, ok;
    char slot[16], psp_id[32];

    /* 1. Initialize psp_gu_2d / psp_tex_ge so psp_tex_ge_frame_end(1) is exercised. */
    psp_gu_2d_init(0);
    psp_tex_ge_frame_end(1);

    /* 2. Slot mapping: BASLUS-20246SYS + RD0..RD9 + invalid reject */
    ok = (psp_saveui_map_slot("BASLUS-20246SYS", slot, sizeof slot, psp_id, sizeof psp_id) == 0 &&
          strcmp(slot, "SYS") == 0 && strcmp(psp_id, "CVS2PSP00SYS") == 0);
    for (i = 0; i < 10 && ok; i++) {
        char in[32], exp_s[8], exp_id[24];
        snprintf(in, sizeof in, "/BASLUS-20246RD%d", i);
        snprintf(exp_s, sizeof exp_s, "RD%d", i);
        snprintf(exp_id, sizeof exp_id, "CVS2PSP00RD%d", i);
        if (psp_saveui_map_slot(in, slot, sizeof slot, psp_id, sizeof psp_id) != 0 ||
            strcmp(slot, exp_s) != 0 || strcmp(psp_id, exp_id) != 0) {
            ok = 0;
        }
    }
    if (psp_saveui_map_slot("BASLUS-20246RDX", slot, sizeof slot, psp_id, sizeof psp_id) == 0) ok = 0;
    if (psp_saveui_map_slot("OTHER-SLOT", slot, sizeof slot, psp_id, sizeof psp_id) == 0) ok = 0;
    savetest_report("slot_map SYS+RD0..RD9", ok, 11, 0);
    if (!ok) fails++;

    /* 3. Runtime EBOOT ICON0.PNG extraction + fallback icon validity */
    {
        unsigned icon_sz = 0, fb_sz = 0;
        int from_eboot = 0;
        const unsigned char *icon = (const unsigned char *)psp_save_get_icon(&icon_sz, &from_eboot);
        const unsigned char *fb = (const unsigned char *)psp_save_get_fallback_icon(&fb_sz);
        int eboot_ok = (icon != NULL && from_eboot == 1 && icon_sz >= 8 &&
                        memcmp(icon, "\x89PNG", 4) == 0);
        int fb_ok = (fb != NULL && fb_sz >= 8 && memcmp(fb, "\x89PNG", 4) == 0);
        savetest_report("icon0 eboot extract", eboot_ok, (int)icon_sz, from_eboot);
        savetest_report("icon0 fallback valid", fb_ok, (int)fb_sz, 0);
        if (!eboot_ok) fails++;
        if (!fb_ok) fails++;
    }

    /* 4. 5,024-byte SYS AUTOSAVE -> AUTOLOAD round-trip */
    fails += verify_roundtrip("BASLUS-20246SYS", PSP_SAVE_SYS_BYTES, 0xA5);

    /* 5. base.size == 1480 enforcement check */
    {
        int psize = psp_save_last_param_size();
        int sz_ok = (psize == PSP_SAVE_PARAM_SIZE);
        savetest_report("base.size == 1480", sz_ok, psize, PSP_SAVE_PARAM_SIZE);
        if (!sz_ok) fails++;
    }

    /* 6. Replay RD0 and RD9 save/load round-trip */
    fails += verify_roundtrip("BASLUS-20246RD0", 4096, 0x31);
    fails += verify_roundtrip("BASLUS-20246RD9", 4096, 0x99);

    /* 7. DELETE check on RD9 (delete, then verify autoload returns 1 = no data) */
    {
        unsigned got = 0;
        int r_del = psp_saveui_delete("BASLUS-20246RD9");
        int r_after = psp_saveui_autoload("BASLUS-20246RD9", rd_buf, 4096, &got);
        int del_ok = (r_del == 0 && r_after == 1);
        savetest_report("delete RD9 + verify", del_ok, r_del, r_after);
        if (!del_ok) fails++;
    }

    psp_gu_2d_shutdown();
    return fails;
}
