/* lsc_2FC878/lsc_StatEnd ee-gcc2.9-991111 -O2 -G0 */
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
void ADXSTM_Close(void *);
void LSC_CallStatFunc(void);
s32 LSC_EntryFileRange(LSC_OBJ *, const char *, void *, s32, s32);
void *memcpy(void *, const void *, unsigned int);
extern char D_00552240[];

void lsc_StatEnd(LSC_OBJ *lsc) {
    s32 nsct = 0;
    void *dir = 0;
    s32 ofst = 0;

    if (lsc->stm != 0) {
        ADXSTM_Close(lsc->stm);
        lsc->stm = 0;
        if (lsc->unk3 == 1) {
            LSC_ENTRY *ent = &lsc->ent[lsc->rpos];
            memcpy(D_00552240, ent->fname, 39);
            dir = ent->dir;
            ofst = ent->ofst;
            nsct = ent->nsct;
        }
        lsc->rpos = (lsc->rpos + 1) % 16;
        lsc->num--;
        if (lsc->num <= 0) {
            LSC_CallStatFunc();
            lsc->stat = 1;
        }
        if (lsc->unk3 == 1) {
            LSC_EntryFileRange(lsc, D_00552240, dir, ofst, nsct);
        }
    }
}
