/* sjrbf/SJRBF_PutChunk ee-gcc2.9-991111 -O2 -G0 */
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
void SJRBF_PutChunk(SJRBF *sj, int id, SJCK *ck) {
    int ofs;
    if (ck->len <= 0 || ck->data == 0) {
        return;
    }
    SJCRS_Lock();
    if (id == 1) {
        sj->ndata += ck->len;
        ofs = ck->data - sj->buf;
        if (ofs < sj->xsize) {
            int n = sj->xsize - ofs;
            n = MIN(ck->len, n);
            memcpy(sj->buf + (sj->bsize + ofs), ck->data, n);
        }
        ofs = ck->data - sj->buf + ck->len;
        if (ofs > sj->bsize) {
            int n = ofs - sj->bsize;
            n = MIN(ck->len, n);
            memcpy(sj->buf, sj->buf + (ofs - n), n);
        }
    } else if (id == 0) {
        sj->nfree += ck->len;
    } else {
        ck->len = 0;
        ck->data = 0;
        if (sj->errfn != 0) {
            sj->errfn(sj->errobj, -3);
        }
    }
    SJCRS_Unlock();
}
