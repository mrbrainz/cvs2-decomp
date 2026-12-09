/* sjuni ee-gcc2.9-991111 -O2 -G0 */
typedef struct { char *data; int len; } SJCK;
typedef struct SJUNI_NODE { struct SJUNI_NODE *next; int pad4; SJCK ck; } SJUNI_NODE;
typedef struct {
    void *vtbl;
    signed char used;
    signed char mode;
    char *uuid;
    SJUNI_NODE *work;
    int nnode;
    SJUNI_NODE *pool;
    SJUNI_NODE *chain[4];
    void (*errfunc)(void *obj, int err);
    void *errobj;
} SJUNI;
void SJCRS_Lock(void);
void SJCRS_Unlock(void);
void SJ_SplitChunk(SJCK *ck, int nbyte, SJCK *ck1, SJCK *ck2);
extern SJUNI sjuni_obj[64];
extern char sjuni_vtbl[];
extern char sjuni_uuid[];
void SJUNI_Error(void *obj, int code);
void SJUNI_Reset(SJUNI *sj);
SJUNI *SJUNI_Create(int mode, void *work, int wksize) {
    int i;
    SJUNI *sj;

    for (i = 0; i < 64; i++) {
        if (sjuni_obj[i].used == 0) break;
    }
    if (i == 64) {
        return 0;
    }
    sj = &sjuni_obj[i];
    sj->used = 1;
    sj->vtbl = sjuni_vtbl;
    sj->mode = mode;
    sj->uuid = sjuni_uuid;
    sj->work = work;
    sj->nnode = wksize / (int)sizeof(SJUNI_NODE);
    sj->errfunc = SJUNI_Error;
    sj->errobj = sj;
    SJUNI_Reset(sj);
    return sj;
}
