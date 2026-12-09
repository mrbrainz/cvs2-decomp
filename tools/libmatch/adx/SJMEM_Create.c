/* sjmem/SJMEM_Create ee-gcc2.9-991111 -O2 -G0 */
typedef struct { char *data; int len; } SJCK;
typedef struct SJMEM { void *vtbl; int used; char *uuid; int ndata; int pos; char *buf; int bsize; void (*errfn)(void *, int); void *errobj; } SJMEM;
void SJCRS_Lock(void);
void SJCRS_Unlock(void);
extern SJMEM sjmem_obj[32];
extern char sjmem_vtbl[];
extern char sjmem_uuid[];
void SJMEM_Error(void *obj, int code);
void SJMEM_Reset(SJMEM *sj);
SJMEM *SJMEM_Create(char *buf, int size) {
    int i;
    SJMEM *sj;
    for (i = 0; i < 32; i++) {
        if (sjmem_obj[i].used == 0) break;
    }
    if (i == 32) {
        return 0;
    }
    sj = &sjmem_obj[i];
    sj->used = 1;
    sj->vtbl = sjmem_vtbl;
    sj->buf = buf;
    sj->bsize = size;
    sj->uuid = sjmem_uuid;
    sj->errfn = SJMEM_Error;
    sj->errobj = sj;
    SJMEM_Reset(sj);
    return sj;
}
