#include "common.h"
#include "plw.h"

void tk_sw_set(void);
void Dcon_Work_Init(void);
void tk_bg_set(void);
void sdStreamFadeOutN(s32);
void sdStreamStopN(void);
void screen_fade_set(s32, s32, s32);
u8 modem_module_initialize(void);
void tk_disp_dialog(s32);
void tk_erase_dialog(s32);
void CpSnd_stream_play(s32);
extern u8 dialog_num_tbl__52[5];
s32 nwSetMenu_ModemRealize(u8 *p);
s32 nwSetMenu_ModemRealize(u8 *p) {
    u8 t;
    u8 t3;
    s16 x;

    tk_sw_set();
    t = p[2];
    switch (t) {
    case 0:
        p[2] = t + 1;
        Sys->unk_000[6] = 0;
        Dcon_Work_Init();
        tk_bg_set();
        sdStreamFadeOutN(0x14);
        *(s16 *)p = 0x14;
        screen_fade_set(-1, 0x14, 0);
        break;
    case 1:
        switch (p[3]) {
        case 0:
            x = *(s16 *)p - 1;
            *(s16 *)p = x;
            if (x == 0) {
                p[3] += 1;
                p[5] = 0;
                p[4] = 0;
                sdStreamStopN();
            }
            break;
        case 1:
            p[7] = modem_module_initialize();
            if (p[7] == 5) {
                p[3] += 1;
                *(s16 *)p = 0x20;
                tk_disp_dialog(0x28);
            } else if (p[7] != 0) {
                p[2] += 1;
                p[3] = 0;
            }
            break;
        case 2:
            x = *(s16 *)p - 1;
            *(s16 *)p = x;
            if (x == 0) {
                p[3] += 1;
            }
            break;
        case 3:
            p[7] = modem_module_initialize();
            if (p[7] != 0) {
                p[3] += 1;
                *(s16 *)p = 0x20;
                tk_erase_dialog(0x28);
            }
            break;
        case 4:
            x = *(s16 *)p - 1;
            *(s16 *)p = x;
            if (x == 0) {
                if (p[7] == 6) {
                    p[3] += 1;
                } else {
                    p[2] += 1;
                    p[3] = 0;
                }
            }
            break;
        case 5:
            p[7] = modem_module_initialize();
            if (p[7] != 0) {
                p[2] += 1;
                p[3] = 0;
            }
            break;
        }
        break;
    case 2:
        t3 = p[3];
        switch (t3) {
        case 0:
            if (p[7] != 4) {
                p[3] = t3 + 1;
                *(s16 *)p = 0xD4;
                tk_disp_dialog(dialog_num_tbl__52[p[7]]);
            } else {
                p[2] = t + 1;
                p[3] = 0;
            }
            break;
        case 1:
            x = *(s16 *)p - 1;
            *(s16 *)p = x;
            if (x == 0) {
                p[2] += 1;
                p[3] = 0;
            }
            break;
        }
        break;
    case 3:
        t3 = p[3];
        switch (t3) {
        case 0:
            p[3] = t3 + 1;
            CpSnd_stream_play(0x1D);
            *(s16 *)p = 0x14;
            screen_fade_set(-1, 0x14, 1);
            break;
        case 1:
            x = *(s16 *)p - 1;
            *(s16 *)p = x;
            if (x != 0) {
                break;
            }
            p[3] += 1;
            Dcon_Work_Init();
            /* fallthrough */
        case 2:
            return p[7];
        }
        break;
    }
    return -1;
}
