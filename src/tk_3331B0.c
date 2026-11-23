#include "common.h"
#include "plw.h"

INCLUDE_ASM("asm/nonmatchings/tk_3331B0", nwSetMenu_DbDownLoad);

INCLUDE_ASM("asm/nonmatchings/tk_3331B0", Set_DownLoadChar);

extern u8 *download_ptr;
extern s32 download_data_length;
extern s32 download_checksum;
s32 Calc_DownloadChecksum(u8 *arg0);
s32 Calc_DownloadChecksum(u8 *arg0) {
    u32 i;
    s32 sum;

    download_ptr = arg0;
    sum = 0;
    for (i = 0; i < (u32)download_data_length; i++) {
        sum += *download_ptr++;
    }
    return download_checksum == sum;
}

void nwDispStr_Html(f32, f32, f32, void *);
extern u8 download_tag_buffer[];
extern f32 download_pos[];
static void tk_eff_mv_00333AF0(void);
static void tk_eff_mv_00333AF0(void) {
    nwDispStr_Html(download_pos[0], download_pos[1], 1245.0f, download_tag_buffer);
    nwDispStr_Html(download_pos[2], download_pos[3], 1245.0f, download_tag_buffer + 0x300);
    nwDispStr_Html(download_pos[4], download_pos[5], 1245.0f, download_tag_buffer + 0x600);
}

extern f32 dcursor_pos[];
extern u8 download_suu;
static void tk_eff_mv3_00333B80(u8 *arg0);
static void tk_eff_mv3_00333B80(u8 *arg0) {
    s8 temp_a1;
    u8 *temp_s0;

    temp_a1 = *(s8 *)(arg0 + 0x20);
    temp_s0 = *(u8 **)(arg0 + 0x14);
    if ((temp_a1 != 0) && (temp_s0[8] == download_suu)) {
        arg0[2] = 1;
        *(s32 *)(arg0 + 0x30) = 0x430C0000;
        *(f32 *)(arg0 + 0x34) = dcursor_pos[3];
        *(s32 *)(arg0 + 0x48) = 0x3F800000;
        *(f32 *)(arg0 + 0x4C) = dcursor_pos[4];
    } else if ((temp_a1 == 0) && ((s32) temp_s0[8] < (s32) download_suu)) {
        arg0[2] = 1;
        *(s32 *)(arg0 + 0x30) = 0;
        *(f32 *)(arg0 + 0x34) = dcursor_pos[temp_s0[8]];
    } else {
        arg0[2] = 0;
    }
    switch (*(s8 *)(arg0 + 5)) {
    case 0:
        *(s8 *)(arg0 + 5) = *(s8 *)(arg0 + 5) + 1;
        *(s32 *)(arg0 + 0x28) = *(s32 *)(arg0 + 0x28) | 0x10;
        *(s32 *)(arg0 + 0x48) = 0x3F800000;
        *(s32 *)(arg0 + 0x4C) = 0x3F800000;
        *(s32 *)(arg0 + 0x50) = 0x3F800000;
        netInit_Cursor(arg0);
    case 1:
    case 2:
        if (temp_s0[0xC] != 0) {
            *(s8 *)(arg0 + 5) = 3;
            netInit_Cursor(arg0);
            return;
        }
        tk_bright_sub(arg0);
        break;
    case 3:
        if (temp_s0[0xC] == 0) {
            *(s8 *)(arg0 + 5) = 0;
            break;
        }
        tk_kettei_sub(arg0);
        break;
    }
}
