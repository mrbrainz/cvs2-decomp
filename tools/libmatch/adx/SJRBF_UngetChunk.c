/* sjrbf/SJRBF_UngetChunk ee-gcc2.9-991111 -O2 -G0 */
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
void SJRBF_UngetChunk(SJRBF *sj, int id, SJCK *ck) {
    int pos;
    if (ck->len <= 0 || ck->data == 0) {
        return;
    }
    SJCRS_Lock();
    if (id == 0) {
        pos = (sj->wpos + sj->bsize - ck->len) % sj->bsize;
        if (pos == (ck->data - sj->buf) % sj->bsize) {
            sj->wpos = pos;
            sj->nfree += ck->len;
        } else {
            if (sj->errfn != 0) {
            sj->errfn(sj->errobj, -3);
        }
        }
    } else if (id == 1) {
        pos = (sj->rpos + sj->bsize - ck->len) % sj->bsize;
        if (pos == (ck->data - sj->buf) % sj->bsize) {
            sj->rpos = pos;
            sj->ndata += ck->len;
        } else {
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
