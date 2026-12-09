/* sj/SJ_SplitChunk ee-gcc2.9-991111 -O2 -G0 */
typedef struct { char *data; int len; } SJCK;
typedef struct SJMEM { void *vtbl; int used; char *uuid; int ndata; int pos; char *buf; int bsize; void (*errfn)(void *, int); void *errobj; } SJMEM;
void SJCRS_Lock(void);
void SJCRS_Unlock(void);
void SJ_SplitChunk(SJCK *ck, int n, SJCK *a, SJCK *b) {
    *a = *ck;
    b->len = a->len;
    if (n < a->len) {
        a->len = n;
    }
    b->len -= a->len;
    if (b->len == 0) {
        b->data = 0;
    } else {
        b->data = a->data + a->len;
    }
}
