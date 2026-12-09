/* lsc_2FC878/lsc_StatWait ee-gcc2.9-991111 -O2 -G0 */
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
void LSC_CallErrFunc(const char *, ...);
void *ADXSTM_OpenFileRangeExRt(char *, void *, s32, s32, SJ_OBJ *);
s32 ADXSTM_GetFileLen(void *);
void ADXSTM_SetBufSize(void *, s32, s32);
void ADXSTM_Seek(void *, s32);
s32 ADXSTM_Start(void *);
extern char D_003D9D48[];
extern char D_003D9D68[];

void lsc_StatWait(LSC_OBJ *lsc) {
    LSC_ENTRY *ent = &lsc->ent[lsc->rpos];

    if (lsc->num > 0) {
        if (lsc->stm == 0) {
            lsc->stm = ADXSTM_OpenFileRangeExRt(ent->fname, ent->dir, ent->ofst, ent->nsct, lsc->sj);
            if (lsc->stm == 0) {
                LSC_CallErrFunc(D_003D9D48, ent->fname);
            }
            lsc->unk2C = (ADXSTM_GetFileLen(lsc->stm) + 2047) / 2048;
            lsc->stm_start = 0;
            ent->rdsct = 0;
        }
        if (lsc->stm_start == 0) {
            ADXSTM_SetBufSize(lsc->stm, lsc->flow_limit, lsc->bufsize);
            ADXSTM_Seek(lsc->stm, 0);
            ADXSTM_Start(lsc->stm);
            lsc->stm_start = 1;
        }
        ent->stat = 1;
    } else if (lsc->stm != 0) {
        LSC_CallErrFunc(D_003D9D68, lsc->num, lsc->stm);
    }
}
