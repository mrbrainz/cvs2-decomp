/* lsc_2FC878/lsc_StatRead ee-gcc2.9-991111 -O2 -G0 */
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
s32 ADXSTM_GetStat(void *);
s32 ADXSTM_Tell(void *);
extern char D_003D9D98[];

void lsc_StatRead(LSC_OBJ *lsc) {
    LSC_ENTRY *ent;
    s32 stat;

    if (lsc->stm == 0) {
        LSC_CallErrFunc(D_003D9D98);
    } else {
        ent = &lsc->ent[lsc->rpos];
        stat = ADXSTM_GetStat(lsc->stm);
        if (stat == 4) {
            lsc->stat = 3;
        } else if (stat == 2) {
            ent->rdsct = ADXSTM_Tell(lsc->stm);
        } else if (stat == 3) {
            ent->rdsct = lsc->unk2C;
            ent->stat = 2;
        }
    }
}
