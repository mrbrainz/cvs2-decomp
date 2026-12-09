/* lsc_2FC750/LSC_Finish ee-gcc2.9-991111 -O2 */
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
void LSC_EntryErrFunc(void (*)(void *, char *), void *);
void lsc_DeleteSvrInt(void);
void LSC_Destroy(LSC_OBJ *);
void *memset(void *, int, unsigned int);
extern LSC_OBJ lsc_obj[8];
s32 lsc_init_cnt;

void LSC_Finish(void) {
    s32 crs;
    s32 i;

    LSC_LockCrs(&crs);
    if (--lsc_init_cnt == 0) {
        for (i = 0; i < 8; i++) {
            if (lsc_obj[i].used == 1) {
                LSC_Destroy(&lsc_obj[i]);
            }
        }
        memset(lsc_obj, 0, sizeof(lsc_obj));
        lsc_DeleteSvrInt();
        LSC_EntryErrFunc(0, 0);
    }
    LSC_UnlockCrs(&crs);
}
