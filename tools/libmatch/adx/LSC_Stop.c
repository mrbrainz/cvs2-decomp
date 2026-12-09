/* lsc_2FBDE0/LSC_Stop ee-gcc2.9-991111 -O2 -G0 */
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
extern char D_003D9C60[];
void ADXSTM_Stop(void *);
void ADXSTM_Close(void *);

void LSC_Stop(LSC_OBJ *lsc) {
    s32 crs;

    if (lsc == 0) {
        LSC_CallErrFunc(D_003D9C60);
        return;
    }
    LSC_LockCrs(&crs);
    if (lsc->stm != 0) {
        if (lsc->stm_start == 1) {
            ADXSTM_Stop(lsc->stm);
            lsc->stm_start = 0;
        }
        ADXSTM_Close(lsc->stm);
        lsc->stm = 0;
    }
    lsc->unk2C = 0;
    lsc->wpos = 0;
    lsc->rpos = 0;
    lsc->num = 0;
    lsc->unk34 = 0;
    lsc->stat = 0;
    LSC_UnlockCrs(&crs);
}
