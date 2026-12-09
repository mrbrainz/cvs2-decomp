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
void SJUNI_Reset(SJUNI *sj) {
    int i;
    SJUNI_NODE *node;

    node = sj->work;
    sj->pool = node;
    for (i = 0; i < sj->nnode - 1; i++) {
        node[i].next = &node[i + 1];
        node[i].ck.data = 0;
        node[i].ck.len = 0;
    }
    node[i].next = 0;
    node[i].ck.data = 0;
    node[i].ck.len = 0;
    for (i = 0; i < 4; i++) {
        sj->chain[i] = 0;
    }
}
