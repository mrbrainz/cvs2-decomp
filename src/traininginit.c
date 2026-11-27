#include "common.h"
#include "plw.h"
#include "m2c.h"
void TrainingWorkSet(void);
extern s16 cmd_buff[];
void CmdBuffInit();

extern CS_TRAIN_WORK CS_Train_Work;
M2C_UNK CS_TrainInit();
void TrainingInit(void);
void TrainingInit(void) {
    CS_TrainInit();
    CS_Train_Work.unk_18 = 0;
    CS_Train_Work.unk_19 = 0;
    CS_Train_Work.unk_1A = 0;
    CS_Train_Work.unk_30 = 0;
    CS_Train_Work.unk_1B = 0;
    CS_Train_Work.unk_1C = 0;
    CS_Train_Work.unk_1E = 0;
    CS_Train_Work.unk_20[0] = 0;
    CS_Train_Work.unk_20[1] = 0;
    CS_Train_Work.unk_20[2] = 0;
    CS_Train_Work.unk_20[3] = 0;
    CS_Train_Work.unk_20[4] = 0;
    CS_Train_Work.unk_20[5] = 0;
    CS_Train_Work.unk_20[6] = 0;
    CS_Train_Work.unk_20[7] = 0;
    CS_Train_Work.unk_31 = 0;
    CS_Train_Work.unk_32 = 0;
    CS_Train_Work.unk_33 = 0;
    CS_Train_Work.unk_34 = 0;
    TrainingWorkSet();
}

static void training_disp(void);
extern s16 vital_buff0[2];
extern s16 vital_total[2];
extern CS_PAUSE_WORK CS_Pause_Work;
extern u16 Psw[];
extern u16 rec_buff[];
void TrainingControll(void);
void TrainingControll(void) {
    PLW *opp;
    CS_TRAIN_WORK *tw;
    s32 i;
    PLW *wk;
    s16 v;
    u16 sw;
    u16 out;
    u16 t;

    tw = &CS_Train_Work;
    if (CS_Train_Work.unk_1B != 0) {
        player_work[0].unk_4EC = &Psw[10];
        player_work[1].unk_4EC = Psw;
    }
    if (Sys->unk_03B[0xB] != 3 || Sys->unk_000[0] != 2 || Sys->unk_000[1] != 1 || Sys->unk_000[2] != 2 || Sys->unk_000[3] != 2) {
        return;
    }
    if (CS_Pause_Work.unk_00 != 0) {
        return;
    }
    wk = player_work;
    for (i = 0; i < 2; i++, wk++) {
        opp = wk->opp;
        wk->unk_549 = 0;
        v = vital_buff0[wk->unk_548];
        if (v != 0) {
            tw->unk_20[wk->unk_548] = v;
        }
        v = vital_total[wk->unk_548];
        if (v != 0) {
            tw->unk_20[wk->unk_548 + 2] = v;
        }
        if (tw->unk_20[wk->unk_548 + 4] < vital_total[wk->unk_548]) {
            tw->unk_20[wk->unk_548 + 4] = vital_total[wk->unk_548];
        }
        if (tw->unk_20[wk->unk_548 + 6] < wk->unk_184) {
            tw->unk_20[wk->unk_548 + 6] = wk->unk_184;
        }
        (&tw->unk_31)[wk->unk_548] = ((u8 *)wk->unk_19E)[0];
        (&tw->unk_33)[wk->unk_548] = ((u8 *)wk->unk_19E)[1];
        if (Sys->unk_000[0x2D] & (1 << i)) {
            continue;
        }
        switch (tw->unk_00[2]) {
        case 0:
            *wk->lever_src = 0;
            break;
        case 1:
            *wk->lever_src = 2;
            break;
        case 2:
            *wk->lever_src = 1;
            break;
        case 3:
            wk->unk_549 = 1;
            break;
        case 4:
            break;
        case 5:
            switch (tw->unk_18) {
            case 0:
                opp->lever_src[0] = 0;
                opp->lever_src[1] = 0;
                if (Sys->unk_13E == 0) {
                    tw->unk_18++;
                    tw->unk_1C = 600;
                    tw->unk_1E = 0;
                    tw->unk_19 = 1;
                    tw->unk_30 = 1;
                }
                break;
            case 1:
                wk->lever_src[0] = opp->lever_src[0];
                wk->lever_src[1] = opp->lever_src[1];
                switch (tw->unk_08[2]) {
                case 0:
                    *opp->lever_src = 0;
                    break;
                case 1:
                    *opp->lever_src = 2;
                    break;
                case 2:
                    *opp->lever_src = 1;
                    break;
                }
                sw = *wk->lever_src;
                out = 0;
                if (sw & 1) out |= 1;
                if (sw & 2) out |= 2;
                if (sw & 4) out |= 4;
                if (sw & 8) out |= 8;
                if (sw & 0x100) out |= 0x10;
                if (sw & 0x200) out |= 0x20;
                if (sw & 0x400) out |= 0x40;
                if (sw & 0x10) out |= 0x80;
                if (sw & 0x20) out |= 0x100;
                if (sw & 0x40) out |= 0x200;
                if (sw & 0x800) out |= 0x400;
                if (sw & 0x80) out |= 0x800;
                if (sw & 0x8000) out |= 0x1000;
                if (sw & 0x4000) out |= 0x2000;
                if ((wk->dir != 0 && wk->unk_548 != 0) || (wk->dir == 0 && wk->unk_548 == 0)) {
                    t = out;
                    out = out & ~0xC;
                    if (t & 4) out |= 8;
                    if (t & 8) out |= 4;
                }
                rec_buff[tw->unk_1E++] = out;
                tw->unk_1C--;
                if (tw->unk_1C <= 0) {
                    rec_buff[tw->unk_1E] = 0x8000;
                    tw->unk_19 = 0;
                    tw->unk_18++;
                    tw->unk_1A = 60;
                }
                break;
            case 2:
                *wk->lever_src = 0;
                *opp->lever_src = 0;
                if (--tw->unk_1A < 0) {
                    tw->unk_18++;
                    tw->unk_1A = 0;
                    tw->unk_30 = 1;
                }
                break;
            case 3:
                *wk->lever_src = 0;
                *opp->lever_src = 0;
                break;
            }
            break;
        case 6:
            if (tw->unk_30 == 0) {
                *wk->lever_src = 0;
                break;
            }
            switch (tw->unk_18) {
            case 0:
                tw->unk_18++;
                if (tw->unk_19 != 0) {
                    rec_buff[tw->unk_1E] = 0x8000;
                    tw->unk_19 = 0;
                }
                tw->unk_1E = 0;
                tw->unk_1C = 0;
                break;
            case 1:
                *wk->lever_src = 0;
                sw = rec_buff[tw->unk_1E++];
                if (sw & 0x8000) {
                    tw->unk_1E = 0;
                    tw->unk_1C = 30;
                    tw->unk_18 = 2;
                    break;
                }
                if ((wk->dir != 0 && wk->unk_548 != 0) || (wk->dir == 0 && wk->unk_548 == 0)) {
                    t = sw;
                    sw = sw & ~0xC;
                    if (t & 4) sw |= 8;
                    if (t & 8) sw |= 4;
                }
                if (sw & 1) *wk->lever_src |= 1;
                if (sw & 2) *wk->lever_src |= 2;
                if (sw & 4) *wk->lever_src |= 4;
                if (sw & 8) *wk->lever_src |= 8;
                if (sw & 0x10) *wk->lever_src |= 0x100;
                if (sw & 0x20) *wk->lever_src |= 0x200;
                if (sw & 0x40) *wk->lever_src |= 0x400;
                if (sw & 0x80) *wk->lever_src |= 0x10;
                if (sw & 0x100) *wk->lever_src |= 0x20;
                if (sw & 0x200) *wk->lever_src |= 0x40;
                if (sw & 0x400) *wk->lever_src |= 0x800;
                if (sw & 0x800) *wk->lever_src |= 0x80;
                if (sw & 0x1000) *wk->lever_src |= 0x8000;
                if (sw & 0x2000) *wk->lever_src |= 0x4000;
                break;
            case 2:
                if (--tw->unk_1C < 0) {
                    tw->unk_1C = 0;
                    tw->unk_18 = 1;
                }
                *wk->lever_src = 0;
                break;
            }
            break;
        }
    }
    training_disp();
}

void TrainingTurboSet(void);
extern s16 vital_buff0[2];
extern s16 vital_total[2];
void TrainingWorkSet(void) {
    s8 p;

    if (Sys->unk_03B[0xB] == 3) {
        p = (Sys->unk_000[0x2D] & 1) ? 1 : 0;
        if (CS_Train_Work.unk_00[0] == 0) {
            Sys->unk_000[p + 0x132] = 2;
        } else if (player_work[p].unk_1E9 == 3) {
            Sys->unk_000[p + 0x132] = 1;
        } else {
            CS_Train_Work.unk_00[0] = 0;
            Sys->unk_000[p + 0x132] = 2;
        }
        Sys->unk_000[p + 0x130] = CS_Train_Work.unk_00[1];
        Sys->unk_000[p + 0x12C] = CS_Train_Work.unk_00[2];
        Sys->unk_000[p + 0x12E] = CS_Train_Work.unk_00[3];
        Sys->unk_000[p + 0x158] = CS_Train_Work.unk_00[4];
        Sys->unk_000[p + 0x182] = CS_Train_Work.unk_00[6];
        Sys->unk_000[p + 0x14E] = CS_Train_Work.unk_00[5];
        if (CS_Train_Work.unk_08[0] == 0) {
            Sys->unk_000[(p ^ 1) + 0x132] = 2;
        } else if (player_work[p ^ 1].unk_1E9 == 3) {
            Sys->unk_000[(p ^ 1) + 0x132] = 1;
        } else {
            CS_Train_Work.unk_08[0] = 0;
            Sys->unk_000[(p ^ 1) + 0x132] = 2;
        }
        Sys->unk_000[(p ^ 1) + 0x130] = CS_Train_Work.unk_08[1];
        Sys->unk_000[(p ^ 1) + 0x12C] = CS_Train_Work.unk_08[2];
        Sys->unk_000[(p ^ 1) + 0x12E] = CS_Train_Work.unk_08[3];
        Sys->unk_000[(p ^ 1) + 0x158] = CS_Train_Work.unk_08[4];
        Sys->unk_000[(p ^ 1) + 0x182] = 0;
        Sys->unk_000[(p ^ 1) + 0x14E] = 0;
        CS_Train_Work.unk_18 = 0;
        TrainingTurboSet();
        Sys->unk_03B[0x19] = CS_Train_Work.unk_10[2];
        Sys->unk_03A = CS_Train_Work.unk_10[3];
        nando_init();
        CmdBuffInit();
        if (CS_Train_Work.unk_10[0] == 0) {
            CS_Train_Work.unk_20[0] = 0;
            CS_Train_Work.unk_20[1] = 0;
            CS_Train_Work.unk_20[2] = 0;
            CS_Train_Work.unk_20[3] = 0;
            CS_Train_Work.unk_20[4] = 0;
            CS_Train_Work.unk_20[5] = 0;
            CS_Train_Work.unk_20[6] = 0;
            CS_Train_Work.unk_20[7] = 0;
            CS_Train_Work.unk_31 = 0;
            CS_Train_Work.unk_32 = 0;
            CS_Train_Work.unk_33 = 0;
            CS_Train_Work.unk_34 = 0;
            vital_buff0[0] = 0;
            vital_total[0] = 0;
            vital_buff0[1] = 0;
            vital_total[1] = 0;
        }
    }
}

extern s8 turbo_tbl__237[5];
void turbo_init(void);
void TrainingTurboSet(void) {
    if (Sys->unk_03B[0xB] == 3) {
        Sys->unk_03B[2] = CS_Train_Work.unk_10[4];
        Sys->unk_03B[0xDC] = turbo_tbl__237[CS_Train_Work.unk_10[4]];
        turbo_init();
    }
}

void CmdBuffPut();
extern CS_PAUSE_WORK CS_Pause_Work;
s32 GTrPrint(s16, s16, s32, const char *, ...);
extern char anon_266_003E21C0[];
extern char anon_267_003E21E0[];
extern char anon_268_003E2200[];
extern char anon_269_003E2220[];
extern char anon_270_003E2240[];
extern char anon_271_003E2260[];
extern char anon_272_003E2270[];
static void training_disp(void) {
    s32 i;
    s32 x;

    if (CS_Pause_Work.unk_00 != 0) {
        return;
    }
    if (CS_Train_Work.unk_10[0] == 0) {
        if (Sys->unk_000[0x2D] == 1) {
            i = 1;
            x = 0x16E;
        } else {
            i = 0;
            x = 0x16;
        }
        GTrPrint((u16)x, 0x60, 8, anon_266_003E21C0, (u16)CS_Train_Work.unk_20[i]);
        GTrPrint((u16)x, 0x70, 8, anon_267_003E21E0, (u16)CS_Train_Work.unk_20[i + 2]);
        GTrPrint((u16)x, 0x80, 8, anon_268_003E2200, CS_Train_Work.unk_20[i + 4]);
        GTrPrint((u16)x, 0x90, 8, anon_269_003E2220, CS_Train_Work.unk_20[i + 6]);
        GTrPrint((u16)x, 0xA0, 8, anon_270_003E2240, (u8)player_work[i].unk_19E[0], (u8)player_work[i].unk_19E[1]);
    }
    if (CS_Train_Work.unk_00[2] == 5) {
        if (Sys->unk_13E != 0) {
            return;
        }
        switch (CS_Train_Work.unk_18) {
        case 0:
        case 1:
            GTrPrint(0xD0, 0xB0, 0x10, anon_271_003E2260, CS_Train_Work.unk_1C / 60);
            break;
        case 2:
        case 3:
            GTrPrint(0xD0, 0xB0, 0x10, anon_272_003E2270);
            break;
        }
    } else {
        CmdBuffPut();
    }
}

void CmdBuffInit(void) {
    memset((s32) (void *)cmd_buff, 0, 0x28);
}

extern CS_TRAIN_WORK CS_Train_Work;
static void draw_cmdbuff();
static void cmd_buff_set(PLW *wk);
void CmdBuffPut(void) {
    if (CS_Train_Work.unk_10[1] == 0) {
        if (Sys->unk_000[0x2D] & 1) {
            cmd_buff_set(player_work);
        }
        if (Sys->unk_000[0x2D] & 2) {
            cmd_buff_set(&player_work[1]);
        }
        SysTransSet((s32 *) draw_cmdbuff);
    }
}

void cmdbuffsubput(PLW *);
static void draw_cmdbuff();
static void draw_cmdbuff(void) {
    if (Sys->unk_000[0x2D] & 1) {
        cmdbuffsubput(player_work);
    }
    if (Sys->unk_000[0x2D] & 2) {
        cmdbuffsubput(&player_work[1]);
    }
}

static void cmddraw(s8 *str, s32 arg1, s32 arg2, s8 arg3);
void cmdbuffsubput(PLW *wk) {
    s16 xs[2] = {0x10, 0x250};
    s8 str[16];
    s8 i;
    s8 n;
    u16 *p;
    s32 y;
    u16 c;
    s32 m;
    u8 b;

    i = 0;
    p = (u16 *)cmd_buff;
    y = 0x60;
    for (; i < 10; i++) {
        c = p[1];
        memset(str, 0, 0x10);
        n = 0;
        if (c != 0) {
            if ((c & 5) == 5) {
                str[n] = 0xD;
                n++;
            } else if ((c & 9) == 9) {
                str[n] = 0xF;
                n++;
            } else if ((c & 6) == 6) {
                str[n] = 0xB;
                n++;
            } else if ((c & 0xA) == 0xA) {
                str[n] = 9;
                n++;
            } else if ((c & 1) == 1) {
                str[n] = 0xE;
                n++;
            } else if ((c & 2) == 2) {
                str[n] = 0xA;
                n++;
            } else if ((c & 4) == 4) {
                str[n] = 0xC;
                n++;
            } else if ((c & 8) == 8) {
                str[n] = 8;
                n++;
            }
            if ((c & 0x100) == 0x100) {
                str[n] = 0;
                n++;
            }
            if ((c & 0x200) == 0x200) {
                str[n] = 1;
                n++;
            }
            if ((c & 0x400) == 0x400) {
                str[n] = 2;
                n++;
            }
            if ((c & 0x10) == 0x10) {
                str[n] = 4;
                n++;
            }
            if ((c & 0x20) == 0x20) {
                str[n] = 5;
                n++;
            }
            if ((c & 0x40) == 0x40) {
                str[n] = 6;
                n++;
            }
            b = ((m = 0x8000) & c) == m;
            if (b) {
                str[n] = 3;
                n++;
            }
            str[n] = -1;
            cmddraw(str, xs[wk->unk_548], (s16)y, wk->unk_548);
            y += 0x20;
        }
        p += 2;
    }
}

static void cmd_buff_set(PLW *wk) {
    typedef struct { s16 a; s16 b; } CB;
    u16 *lv;
    s32 i;
    u16 sw;
    CB *p;

    lv = wk->lever_src;
    sw = (s16)lv[0] & 0xF;
    sw |= (u16)((s16)lv[2] & 0x8770);
    if ((lv[1] & 0xF) && sw == (u16)cmd_buff[1]) {
        if (cmd_buff[0] < 999) {
            cmd_buff[0]++;
        }
        return;
    }
    if (sw) {
        for (i = 9, p = (CB *)&cmd_buff[18]; i > 0; i--) {
            *p = p[-1];
            p--;
        }
        cmd_buff[1] = sw;
        cmd_buff[0] = 1;
    }
}

typedef struct { f32 x, y, w; s32 r0, r1, col; } CDSpr;
static void subsprset(void *arg0, s32 arg1);
void cpSprPut(s32, void *);
void cpSprPut();
static void cmddraw(s8 *str, s32 arg1, s32 arg2, s8 arg3);
static void cmddraw(s8 *str, s32 arg1, s32 arg2, s8 arg3) {
    CDSpr a[2];
    s32 i;

    a[0].x = a[1].x = (f32) arg1;
    a[0].y = a[1].y = (f32) arg2;
    a[1].w = 10.0f;
    a[0].w = 10.0f;
    a[1].col = -1;
    a[0].col = -1;
    i = 0;
    a[1].x = 32.0f + a[0].x;
    a[1].y = 32.0f + a[0].y;
    while (str[i] >= 0) {
        subsprset(a, str[i]);
        cpSprPut(0x870, a);
        i++;
        if (arg3 == 0) {
            a[0].x = 32.0f + a[0].x;
        } else {
            a[0].x = a[0].x - 32.0f;
        }
        a[1].x = 32.0f + a[0].x;
    }
}

static void subsprset(void *arg0, s32 arg1) {
    s32 m;
    s32 d;

    arg1 = (s8)arg1;
    m = arg1 % 4;
    M2C_FIELD(arg0, f32 *, 0xC) = (f32) m / 4.0f;
    d = arg1 / 4;
    M2C_FIELD(arg0, f32 *, 0x10) = (f32) d / 4.0f;
    M2C_FIELD(arg0, f32 *, 0x24) = (f32) (m + 1) / 4.0f;
    M2C_FIELD(arg0, f32 *, 0x28) = (f32) (d + 1) / 4.0f;
}
