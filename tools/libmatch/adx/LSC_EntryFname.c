/* lsc_2FBDE0/LSC_EntryFname ee-gcc2.9-991111 -O2 -G0 */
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
extern char D_003D9C40[];
void *ADXSTM_OpenFname(const char *, SJ_OBJ *);
s32 ADXSTM_GetFileLen(void *);
void ADXSTM_Close(void *);
s32 LSC_EntryFileRange(LSC_OBJ *, const char *, void *, s32, s32);

s32 LSC_EntryFname(LSC_OBJ *lsc, const char *fname) {
    void *stm;
    s32 nsct;

    stm = ADXSTM_OpenFname(fname, lsc->sj);
    if (stm == 0) {
        LSC_CallErrFunc(D_003D9C40, fname);
    }
    nsct = (ADXSTM_GetFileLen(stm) + 0x7FF) / 0x800;
    ADXSTM_Close(stm);
    return LSC_EntryFileRange(lsc, fname, 0, 0, nsct);
}
