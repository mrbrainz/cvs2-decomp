#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/tk_312150", nwSetMenu_BalloonMessage);

void nfSetScale(f32, f32);
void nfDisp(f32, f32, f32, void *);
extern u8 edit_serifu_work[];
extern f32 net_mess_pos_tbl[];
static void tk_eff_mv_003126B0(void);
static void tk_eff_mv_003126B0(void) {
    s32 i;
    u8 *work;
    f32 *pos;

    nfSetColor(1);
    nfSetScale(1.0f, 1.0f);
    i = 0;
    work = edit_serifu_work;
    pos = net_mess_pos_tbl;
    do {
        nfDisp(pos[0], pos[1], 1245.0f, work);
        i += 1;
        work += 0x12;
        pos += 2;
    } while (i < 6);
}

M2C_UNK tk_bright_sub(void *);
s32 tk_kettei_sub(void *);
extern u8 mess_cur_x;
extern u8 mess_cur_y;
extern f32 mess_in_pos_tbl[16];
static void tk_eff0_mv_00312740(u8 *wk);
static void tk_eff0_mv_00312740(u8 *wk) {
    u8 *sub;
    s8 r;

    r = *(s8 *)(wk + 4);
    sub = *(u8 **)(wk + 0x14);
    switch (r) {
    case 0:
        *(s8 *)(wk + 4) = r + 1;
        *(s8 *)(wk + 2) = 1;
        /* fallthrough */
    case 1:
        *(f32 *)(wk + 0x30) = mess_in_pos_tbl[mess_cur_y * 4 + mess_cur_x * 2];
        *(f32 *)(wk + 0x34) = mess_in_pos_tbl[mess_cur_y * 4 + mess_cur_x * 2 + 1];
        *(f32 *)(wk + 0x38) = 0.05f;
        if (sub[0xC] != 0) {
            *(s8 *)(wk + 4) += 1;
            break;
        }
        tk_bright_sub(wk);
        break;
    case 2:
        if (sub[0xC] == 0) {
            *(s8 *)(wk + 4) = 0;
            break;
        }
        tk_kettei_sub(wk);
        break;
    }
}
