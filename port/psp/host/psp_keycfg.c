/* Button config for a PSP (clang o32, P228): player 1 only, centred, with the four face buttons, R and L. psp_pad.c sends the
 * R trigger as R1 (H punch) and L as R2 (H kick); L1, L2 and VIBRATE have nothing here, so their rows are hidden and the
 * cursor skips them. Both screens keep the game's code and settings: Options, CONTROLLER SETTINGS (button_config_move and its
 * models, src/bt.c) and the pause menu (CS_PauseMove03, src/cs_2DACE0.c). The functions here win over the matched ones,
 * which stay linked as <name>__matched. */
#include <stdint.h>
#include <string.h>

/* Rows of both screens: 0-7 square, triangle, R1, cross, circle, R2, L1, L2; 8 VIBRATE, 9 DEFAULT SETTINGS, 10 EXIT. */
enum { ROW_R = 2, ROW_L = 5, ROW_LAST = 5, ROW_DEFAULT = 9, ROW_EXIT = 10 };
static int hidden(int row) { return row > ROW_LAST && row < ROW_DEFAULT; }
static int skip(int old, int row) { return !hidden(row) ? row : old <= ROW_LAST ? ROW_DEFAULT : ROW_LAST; }

/* ---- Options, CONTROLLER SETTINGS ---- */
extern uint8_t *Sys;
#define CURSOR (*(int16_t *)(Sys + 8))
void button_config_move__matched(void);
void bt_model_000__matched(uint8_t *w);
void bt_model_001__matched(uint8_t *w);
void bt_model_002__matched(uint8_t *w);
void bt_model_003__matched(uint8_t *w);
void bt_model_004__matched(uint8_t *w);

/* The R and L badges: the sheet's R1 and L1 (texture 0x891 of load 0x25; AFS02 #180) without the 1, the letter in the middle. */
extern signed char TexCtrlWork[];
extern int TexWork[];
int flReloadTexture(int, void *);
int flSetRenderState(int, int);
int flps0F00(const void *);
void flmatInit(void *);
void flvecrRotTransPers(void *, void *);
int cpSetTrnslMode(int, int);
int SysTransSet(void *);

static void badge(float x, float y, int v, unsigned rgb) {
    static const struct { short u, w, wide; } part[5] = {   /* texels from u, w of them, drawn this wide: 28 in all */
        { 162, 5, 5 }, { 175, 2, 5 }, { 167, 8, 8 }, { 175, 2, 4 }, { 184, 6, 6 } };
    float m[16], in[4] = { 0, 0, -11.9f, 0 }, out[4];
    int i, tex, slot = TexCtrlWork[0x891];
    if (slot < 0 || (tex = TexWork[slot]) == -1) return;
    flmatInit(m);
    flSetRenderState(0x19, (int)m);
    flvecrRotTransPers(out, in);
    flSetRenderState(0x61, 0);
    cpSetTrnslMode(4, 5);                                   /* alpha blend, the game's usual state */
    flReloadTexture(1, &tex);
    flSetRenderState(4, tex);
    x -= 14;
    for (i = 0; i < 5; i++) {
        struct { float x0, y0, z0, w0, x1, y1, z1, w1; unsigned col; float u0, v0, u1, v1; } r;
        r.x0 = x; r.x1 = x += part[i].wide;
        r.y0 = y - 10; r.y1 = y + 10;
        r.z0 = r.z1 = out[2];
        r.w0 = r.w1 = 1;
        r.col = 0xFF000000u | rgb;
        r.u0 = part[i].u / 256.0f; r.u1 = (part[i].u + part[i].w) / 256.0f;
        r.v0 = v / 256.0f; r.v1 = (v + 20) / 256.0f;
        flps0F00(&r);
    }
}

#define BADGE_X 262
#define BADGE_Y(row) (102.0f + 46.0f * (row))
static void badges_draw(void) {
    unsigned rgb = CURSOR >= ROW_EXIT ? 0x595959 : 0xFFFFFF;   /* op_argb_tbl[5] and [0], as the other badges */
    badge(BADGE_X, BADGE_Y(ROW_R), 198, rgb);
    badge(BADGE_X, BADGE_Y(ROW_L), 166, rgb);
}

void button_config_move(void) {
    int state = Sys[6], old = CURSOR;
    button_config_move__matched();
    if (state == 3) CURSOR = (int16_t)skip(old, CURSOR);
    if (state >= 2 && Sys[6] >= 2 && Sys[6] <= 5) SysTransSet((void *)badges_draw);   /* after the models: the corners are see-through */
}

/* Player 1's column is 410 left of the middle (player 2's is 820 to its right). The six buttons share the height of the
 * game's eight and VIBRATE: 132 apart, not 90. */
#define MIDDLE 410.0f
#define PITCH -132.0f
enum { KEEP_Y = -1 };
static void place(void (*matched)(uint8_t *), uint8_t *w, int row, int hide) {
    int dead = w[4] == 0x63;                                /* this call gives the work back */
    matched(w);
    if (dead) return;
    *(float *)(w + 0x30) = MIDDLE;
    if (row >= 0 && row <= ROW_LAST) *(float *)(w + 0x34) = PITCH * row;
    if (hide || w[0x20]) w[2] = 0;
}
void bt_model_000(uint8_t *w) {                             /* the cursor's bar */
    int dead = w[4] == 0x63;
    place(bt_model_000__matched, w, CURSOR, 0);
    if (dead) return;
    if (CURSOR >= ROW_EXIT) *(float *)(w + 0x30) += 51.0f;
    *(float *)(w + 0x38) = -2.0f;                           /* behind 1P: at one depth it hid it once moved */
}
void bt_model_001(uint8_t *w) {                             /* a button's badge */
    place(bt_model_001__matched, w, w[0x21], hidden(w[0x21]) || w[0x21] == ROW_R || w[0x21] == ROW_L);
}
void bt_model_002(uint8_t *w) { place(bt_model_002__matched, w, KEEP_Y, 0); }                  /* 1P and the frame */
void bt_model_003(uint8_t *w) { place(bt_model_003__matched, w, w[0x21], hidden(w[0x21])); }   /* settings, the last rows */
void bt_model_004(uint8_t *w) { place(bt_model_004__matched, w, w[0x21], hidden(w[0x21])); }   /* the arrows */

/* ---- Pause menu ---- */
extern int8_t CS_Pause_Work[], btn_y[], p03_top[];
extern uint8_t btn_w[];
extern char *pause_str[], *btn_str1[], *btn_str2[];
void CS_PauseMove__matched(int8_t *wk);
void CS_PauseMove030(void *wk);
void CS_PauseMove031_sub(int wk, int player);
void CS_PauseMove032(void *wk);
void CS_PauseDrawSaver(void);
void key_cfg_st(void);
void draw_mado(int x, int y, int w, int h);
void draw_cursor(int16_t *wk, int x, int w, int y, int player);
void pause_pr(int x, int y, int col, const char *fmt, ...);

enum { BOX_W = 320, BOX_X = (640 - BOX_W) / 2, TITLE_Y = 120, BOX_Y = TITLE_Y + 48, BOX_H = 192 };   /* 240 in the middle */
static void print_c(const char *s, int x, int w, int y, int col) {
    pause_pr(x + (w - (int)strlen(s) * 14) / 2, y, col, s);
}
static void keycfg_draw(void) {
    static const int8_t rows[8] = { 0, 1, 2, 3, 4, 5, ROW_DEFAULT, ROW_EXIT };
    int i, col = CS_Pause_Work[4] ? 0x10 : 0x13;
    draw_mado(BOX_X, TITLE_Y, BOX_W, 32);
    print_c(pause_str[2], BOX_X, BOX_W, TITLE_Y + 8, 0x10);
    draw_mado(BOX_X, BOX_Y, BOX_W, BOX_H);
    for (i = 0; i < 8; i++) {
        int row = rows[i], y = BOX_Y + 8 + 20 * (i + (row > ROW_LAST));   /* a blank line before DEFAULT SETTINGS */
        if (row == btn_y[0] && CS_Pause_Work[4]) draw_cursor((int16_t *)CS_Pause_Work, BOX_X, BOX_W, y, 0);
        if (row > ROW_LAST) {
            print_c(btn_str1[row], BOX_X, BOX_W, y, col);
            continue;
        }
        print_c(row == ROW_R ? "R" : row == ROW_L ? "L" : btn_str1[row], BOX_X, BOX_W / 2, y, col);
        print_c(btn_str2[p03_top[row] + btn_w[row]], BOX_X + BOX_W / 2 - 8, BOX_W / 2, y, col);
    }
}

void CS_PauseMove(int8_t *unused) {
    int8_t *wk = CS_Pause_Work;
    int old = btn_y[0];
    if ((wk[0] & 4) || wk[0xC] != 3) { CS_PauseMove__matched(unused); return; }
    if (wk[0xD] == 1) {
        CS_PauseMove031_sub((int)wk, 0);
        btn_y[0] = (int8_t)skip(old, btn_y[0]);
        key_cfg_st();
    } else if (wk[0xD] == 2) {
        CS_PauseMove032(wk);
    } else {
        CS_PauseMove030(wk);
    }
    SysTransSet((void *)keycfg_draw);
    SysTransSet((void *)CS_PauseDrawSaver);
}
