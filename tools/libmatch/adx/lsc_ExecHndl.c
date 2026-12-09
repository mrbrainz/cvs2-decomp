/* lsc_2FC878/lsc_ExecHndl ee-gcc2.9-991111 -O2 -G0 */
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
    s8 pause;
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
void lsc_StatRead(LSC_OBJ *);
void lsc_StatEnd(LSC_OBJ *);
void lsc_StatWait(LSC_OBJ *);

void lsc_ExecHndl(LSC_OBJ *lsc) {
    if (lsc->pause != 1) {
        if (lsc->stat == 2 && lsc->num > 0) {
            if (lsc->ent[lsc->rpos].stat == 1) {
                lsc_StatRead(lsc);
            }
            if (lsc->ent[lsc->rpos].stat == 2) {
                lsc_StatEnd(lsc);
            }
            if (lsc->ent[lsc->rpos].stat == 0) {
                lsc_StatWait(lsc);
            }
        }
    }
}
