/* lsc_2FBDE0/LSC_EntryFileRange ee-gcc2.9-991111 -O2 -G0 */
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
extern char D_003D9C88[];
char *strncpy(char *, const char *, unsigned int);

s32 LSC_EntryFileRange(LSC_OBJ *lsc, const char *fname, void *dir, s32 ofst, s32 nsct) {
    LSC_ENTRY *ent;
    s32 id;
    s32 prev;

    if (lsc == 0) {
        LSC_CallErrFunc(D_003D9C60);
        return -1;
    }
    if (lsc->num >= 16) {
        return -1;
    }
    if (fname == 0) {
        LSC_CallErrFunc(D_003D9C88, 0);
        return -1;
    }
    prev = (lsc->wpos + 15) % 16;
    if (lsc->ent[prev].id == 0x7FFFFFFF) {
        id = 0;
    } else {
        id = lsc->ent[prev].id + 1;
    }
    ent = &lsc->ent[lsc->wpos];
    ent->id = id;
    strncpy(ent->fname, fname, sizeof(ent->fname));
    ent->dir = dir;
    ent->ofst = ofst;
    ent->nsct = nsct;
    ent->stat = 0;
    ent->rdsct = 0;
    lsc->wpos = (lsc->wpos + 1) % 16;
    lsc->num++;
    if (lsc->stat == 1) {
        lsc->stat = 2;
    }
    return id;
}
