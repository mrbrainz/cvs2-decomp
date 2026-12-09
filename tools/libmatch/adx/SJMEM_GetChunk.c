/* sjmem/SJMEM_GetChunk ee-gcc2.9-991111 -O2 -G0 */
typedef struct { char *data; int len; } SJCK;
typedef struct SJMEM { void *vtbl; int used; char *uuid; int ndata; int pos; char *buf; int bsize; void (*errfn)(void *, int); void *errobj; } SJMEM;
void SJCRS_Lock(void);
void SJCRS_Unlock(void);
void SJMEM_GetChunk(SJMEM *sj, int id, int nbyte, SJCK *ck) {
    SJCRS_Lock();
    if (id == 0) {
        ck->len = 0;
        ck->data = 0;
    } else if (id == 1) {
        ck->len = sj->ndata < nbyte ? sj->ndata : nbyte;
        ck->data = sj->buf + sj->pos;
        sj->pos += ck->len;
        sj->ndata -= ck->len;
    } else {
        ck->len = 0;
        ck->data = 0;
        if (sj->errfn != 0) {
            sj->errfn(sj->errobj, -3);
        }
    }
    SJCRS_Unlock();
}
