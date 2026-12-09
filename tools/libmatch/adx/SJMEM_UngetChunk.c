/* sjmem/SJMEM_UngetChunk ee-gcc2.9-991111 -O2 -G0 */
typedef struct { char *data; int len; } SJCK;
typedef struct SJMEM { void *vtbl; int used; char *uuid; int ndata; int pos; char *buf; int bsize; void (*errfn)(void *, int); void *errobj; } SJMEM;
void SJCRS_Lock(void);
void SJCRS_Unlock(void);
void SJMEM_UngetChunk(SJMEM *sj, int id, SJCK *ck) {
    int pos, ndata;
    if (ck->len <= 0 || ck->data == 0) {
        return;
    }
    SJCRS_Lock();
    if (id == 0) {
        if (sj->errfn != 0) {
            sj->errfn(sj->errobj, -3);
        }
    } else if (id == 1) {
        pos = sj->pos - ck->len;
        if (pos < 0) pos = 0;
        sj->pos = pos;
        ndata = sj->ndata + ck->len;
        if (ndata > sj->bsize) ndata = sj->bsize;
        sj->ndata = ndata;
        if (sj->pos != ck->data - sj->buf) {
            if (sj->errfn != 0) {
                sj->errfn(sj->errobj, -3);
            }
        }
    } else {
        ck->len = 0;
        ck->data = 0;
        if (sj->errfn != 0) {
            sj->errfn(sj->errobj, -3);
        }
    }
    SJCRS_Unlock();
}
