typedef int s32;

typedef struct {
    s32 unk00;
    s32 unk04;
    s32 unk08;
    void *outsj[2];
} ADXSJD_OBJ;

void ADXSJD_SetOutSj(ADXSJD_OBJ *sjd, s32 chno, void *sj) {
    sjd->outsj[chno] = sj;
}
