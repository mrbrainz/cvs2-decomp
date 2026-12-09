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
void SJUNI_GetChunk(SJUNI *sj, int id, int nbyte, SJCK *ck) {
    SJCK ck1;
    SJCK ck2;
    SJUNI_NODE *node;

    if ((unsigned int)id >= 4) {
        if (sj->errfunc != 0) {
            sj->errfunc(sj->errobj, -3);
        }
        ck->data = 0;
        ck->len = 0;
        return;
    }
    SJCRS_Lock();
    node = sj->chain[id];
    if (node == 0) {
        ck->data = 0;
        ck->len = 0;
    } else {
        ck1 = node->ck;
        if (ck1.len <= nbyte) {
            *ck = ck1;
            sj->chain[id] = node->next;
            node->next = sj->pool;
            sj->pool = node;
        } else if (sj->mode == 1) {
            SJ_SplitChunk(&ck1, nbyte, &ck1, &ck2);
            *ck = ck1;
            node->ck = ck2;
        } else {
            ck->data = 0;
            ck->len = 0;
        }
    }
    SJCRS_Unlock();
}
