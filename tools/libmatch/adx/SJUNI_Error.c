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
void SJUNI_Error(void *obj, int code) {
    for (;;) {
    }
}
