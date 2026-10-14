typedef int s32; typedef short s16; typedef signed char s8;
typedef struct { s8 p[0xA4]; s16 unk_A4; } W;
void get_tbl_num(W *wk, s16 *tbl) {
    s32 n = 0;
    while (1) {
        if (*tbl == 0) break;
        if (*tbl == -1) break;
        tbl++;
        n++;
    }
    if (n == 0) {
        while (1) {}
    }
    wk->unk_A4 = n - 1;
}
