/* sjmem/SJMEM_IsGetChunk ee-gcc2.9-991111 -O2 -G0 */
typedef struct { char *data; int len; } SJCK;
typedef struct SJMEM { void *vtbl; int used; char *uuid; int ndata; int pos; char *buf; int bsize; void (*errfn)(void *, int); void *errobj; } SJMEM;
void SJCRS_Lock(void);
void SJCRS_Unlock(void);
int SJMEM_IsGetChunk(SJMEM *sj, int id, int nbyte, int *rbyte) {
    int n;
    SJCRS_Lock();
    if (id == 0) {
        n = 0;
    } else if (id == 1) {
        n = sj->ndata < nbyte ? sj->ndata : nbyte;
    } else {
        n = 0;
        if (sj->errfn != 0) {
            sj->errfn(sj->errobj, -3);
        }
    }
    *rbyte = n;
    SJCRS_Unlock();
    return n == nbyte;
}
