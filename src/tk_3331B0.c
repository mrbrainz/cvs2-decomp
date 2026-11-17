#include "common.h"
#include "plw.h"

INCLUDE_ASM("asm/nonmatchings/tk_3331B0", nwSetMenu_DbDownLoad);

INCLUDE_ASM("asm/nonmatchings/tk_3331B0", Set_DownLoadChar);

INCLUDE_ASM("asm/nonmatchings/tk_3331B0", Calc_DownloadChecksum);

void nwDispStr_Html(f32, f32, f32, void *);
extern u8 download_tag_buffer[];
extern f32 download_pos[];
static void tk_eff_mv_00333AF0(void);
static void tk_eff_mv_00333AF0(void) {
    nwDispStr_Html(download_pos[0], download_pos[1], 1245.0f, download_tag_buffer);
    nwDispStr_Html(download_pos[2], download_pos[3], 1245.0f, download_tag_buffer + 0x300);
    nwDispStr_Html(download_pos[4], download_pos[5], 1245.0f, download_tag_buffer + 0x600);
}

INCLUDE_ASM("asm/nonmatchings/tk_3331B0", tk_eff_mv3_00333B80);
