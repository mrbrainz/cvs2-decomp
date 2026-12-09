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
void SJUNI_PutChunk(SJUNI *sj, int id, SJCK *ck) {
    SJUNI_NODE **chain;
    SJUNI_NODE *node;

    if ((unsigned int)id >= 4) {
        if (sj->errfunc != 0) {
            sj->errfunc(sj->errobj, -3);
        }
        return;
    }
    if (ck->len <= 0 || ck->data == 0) {
        return;
    }
    SJCRS_Lock();
    chain = &sj->chain[id];
    node = 0;
    while (*chain != 0) {
        node = *chain;
        chain = &node->next;
    }
    if (sj->mode == 1 && node != 0 && node->ck.data + node->ck.len == ck->data) {
        node->ck.len += ck->len;
    } else {
        node = sj->pool;
        if (node == 0) {
            if (sj->errfunc != 0) {
                sj->errfunc(sj->errobj, -3);
            }
        } else {
            sj->pool = node->next;
            node->next = 0;
            node->ck = *ck;
            *chain = node;
        }
    }
    SJCRS_Unlock();
}
