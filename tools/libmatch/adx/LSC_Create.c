/* lsc_2FBDE0/LSC_Create ee-gcc2.9-991111 -O2 -G0 */
typedef signed char s8;
typedef int s32;

typedef struct SJ_OBJ SJ_OBJ;
typedef struct {
    s32 pad0[9];
    s32 (*GetNumData)(SJ_OBJ *, s32);
} SJ_IF;
struct SJ_OBJ {
    SJ_IF *vtbl;
};

typedef struct {
    s32 id;
    char fname[0x28];
    void *dir;
    s32 ofst;
    s32 nsct;
    s32 stat;
    s32 rdsct;
} LSC_ENTRY;

typedef struct {
    s8 used;
    s8 stat;
    s8 stm_start;
    s8 unk3;
    s32 unk4;
    SJ_OBJ *sj;
    s32 unkC;
    s32 unk10;
    s32 flow_limit;
    s32 bufsize;
    s32 wpos;
    s32 rpos;
    s32 num;
    void *stm;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    LSC_ENTRY ent[16];
} LSC_OBJ;

void LSC_LockCrs(s32 *);
void LSC_UnlockCrs(s32 *);
void LSC_CallErrFunc(const char *, ...);
extern char D_003D9BE8[];
extern char D_003D9C18[];
LSC_OBJ *lsc_Alloc(void);

LSC_OBJ *LSC_Create(SJ_OBJ *sj) {
    s32 crs;
    LSC_OBJ *lsc;
    s32 i;

    if (sj == 0) {
        LSC_CallErrFunc(D_003D9BE8);
        return 0;
    }
    LSC_LockCrs(&crs);
    lsc = lsc_Alloc();
    if (lsc == 0) {
        LSC_CallErrFunc(D_003D9C18);
    } else {
        lsc->stat = 0;
        lsc->sj = sj;
        lsc->bufsize = sj->vtbl->GetNumData(sj, 0) + sj->vtbl->GetNumData(sj, 1);
        lsc->flow_limit = lsc->bufsize * 8 / 10;
        for (i = 0; i < 16; i++) {
            lsc->ent[i].stat = 0;
        }
        lsc->used = 1;
    }
    LSC_UnlockCrs(&crs);
    return lsc;
}
