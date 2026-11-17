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

INCLUDE_ASM("asm/nonmatchings/tk_312150", tk_eff0_mv_00312740);
