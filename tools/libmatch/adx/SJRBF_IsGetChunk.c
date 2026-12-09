/* sjrbf/SJRBF_IsGetChunk ee-gcc2.9-991111 -O2 -G0 */
typedef struct { char *data; int len; } SJCK;
typedef struct SJRBF { void *vtbl; int used; char *uuid; int ndata; int nfree; int wpos; int rpos; char *buf; int bsize; int xsize; void (*errfn)(void *, int); void *errobj; } SJRBF;
#define MIN(a, b) ((a) < (b) ? (a) : (b))
void SJCRS_Lock(void);
void SJCRS_Unlock(void);
void *memcpy(void *, const void *, unsigned int);
void SJRBF_Error(void *obj, int code);
void SJRBF_Reset(SJRBF *sj);
extern SJRBF sjrbf_obj[64];
extern char sjrbf_vtbl[];
extern char sjrbf_uuid[];
int SJRBF_IsGetChunk(SJRBF *sj, int id, int nbyte, int *rbyte) {
    int n;
    SJCRS_Lock();
    if (id == 0) {
        n = sj->bsize - sj->wpos + sj->xsize;
        n = MIN(sj->nfree, n);
        n = MIN(n, nbyte);
    } else if (id == 1) {
        n = sj->bsize - sj->rpos + sj->xsize;
        n = MIN(sj->ndata, n);
        n = MIN(n, nbyte);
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
