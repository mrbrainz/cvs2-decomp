/* sjrbf/SJRBF_Create ee-gcc2.9-991111 -O2 -G0 */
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
SJRBF *SJRBF_Create(char *buf, int bsize, int xsize) {
    int i;
    SJRBF *sj;
    SJCRS_Lock();
    for (i = 0; i < 64; i++) {
        if (sjrbf_obj[i].used == 0) break;
    }
    if (i == 64) {
        sj = 0;
    } else {
        sj = &sjrbf_obj[i];
        sj->used = 1;
        sj->vtbl = sjrbf_vtbl;
        sj->buf = buf;
        sj->bsize = bsize;
        sj->xsize = xsize;
        sj->uuid = sjrbf_uuid;
        sj->errfn = SJRBF_Error;
        sj->errobj = sj;
        SJRBF_Reset(sj);
    }
    SJCRS_Unlock();
    return sj;
}
