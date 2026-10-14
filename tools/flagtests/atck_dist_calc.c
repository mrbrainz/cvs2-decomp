typedef short s16; typedef signed char s8; typedef unsigned char u8;
int abs(int);
typedef struct { s16 x0, y0, x1, y1; s8 pad[24]; } BOX;
typedef struct { u8 pad[9]; u8 idx; } CHR;
typedef struct { s8 p0[0x3E]; s16 x; s8 p1[0xA4 - 0x40]; s8 dir; s8 p2[0xB8 - 0xA5]; CHR *chr; s8 p3[0x170 - 0xBC]; BOX *box; } W;
s16 atck_dist_calc(W *em, W *wk) { BOX *b; s16 d; b = wk->box; b += wk->chr->idx; if (wk->dir) d = b->x1 - b->x0; else d = b->x0 - b->x1; d += wk->x; return abs((s16)(em->x - d)); }
