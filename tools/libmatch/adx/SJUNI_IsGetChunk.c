/* sjuni ee-gcc2.9-991111 -O2 -G0 */
typedef struct { char *data; int len; } SJCK;
typedef struct SJUNI_NODE SJUNI_NODE;
struct SJUNI_NODE { SJUNI_NODE *next; int pad4; SJCK ck; };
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
int SJUNI_IsGetChunk(SJUNI *sj, int id, int nbyte, int *rbyte) {
    SJCK ck;
    SJUNI_NODE *node;

    *rbyte = 0;
    if ((unsigned int)id >= 4) {
        if (sj->errfunc != 0) {
            sj->errfunc(sj->errobj, -3);
        }
        return 0;
    }
    node = sj->chain[id];
    if (node != 0) {
        ck = node->ck;
    } else {
        return 0;
    }
    *rbyte = ck.len;
    if (sj->mode == 1) { if (ck.len >= nbyte) { return 1; } return 0; } else { if (ck.len == nbyte) { return 1; } return 0; } }
