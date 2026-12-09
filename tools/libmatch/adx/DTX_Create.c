/* dtx/DTX_Create ee-gcc2.9-991111 -O2 */
typedef struct { unsigned int src, dest, size, attr; } DMA;
typedef struct { int dat[15]; int cnt; } DTX_CTL;
typedef struct {
    signed char used;
    signed char stat;
    void *rmt;
    int cnt;
    unsigned char *buf;
    int dtsize;
    DTX_CTL *ctl;
    int iopbuf;
    int size;
    void (*rcvcbf)(void *, void *, int);
    void *rcvobj;
    void (*sndcbf)(void *, void *, int);
    void *sndobj;
    DMA dma;
    int dmaid;
} DTX_OBJ;
extern DTX_OBJ dtx_clnt[8];
typedef struct { int hdr[9]; void *serve; } CD;
extern CD dtx_cd;
extern int D_00550040[64], D_00550140[64];
int sceSifCallRpc(void *, unsigned int, unsigned int, void *, int, void *, int, void *, void *);
int printf(const char *, ...);
void *memset(void *, int, unsigned int);
void SJCRS_Lock(void);
void SJCRS_Unlock(void);
void InvalidDCache(void *, void *);
void SyncDCache(void *, void *);
unsigned int sceSifSetDma(DMA *, int);
void DTX_ExecHndl(DTX_OBJ *);
void DTX_Destroy(DTX_OBJ *);
void dtx_def_rcvcbf(void *, void *, int);
void dtx_def_sndcbf(void *, void *, int);

extern char D_003D9418[], D_003D9438[], D_003D9458[], D_003D9470[], D_003D9488[];
void *dtx_create_rmt(int, void *, int, int);

DTX_OBJ *DTX_Create(unsigned int id, unsigned char *eebuf, int iopbuf, int size) {
    DTX_OBJ *dtx;

    if ((int)eebuf & 0x3F) {
        printf(D_003D9418);
        return 0;
    }
    if (iopbuf & 0x1F) {
        printf(D_003D9438);
        return 0;
    }
    if (size & 0x3F) {
        printf(D_003D9458, size);
        return 0;
    }
    if (id >= 8) {
        printf(D_003D9470, id);
        return 0;
    }
    dtx = &dtx_clnt[id];
    if (dtx->used != 0) return 0;
    dtx->rmt = dtx_create_rmt(id, eebuf, iopbuf, size);
    if (dtx->rmt == 0) {
        printf(D_003D9488);
        return 0;
    }
    dtx->cnt = 0;
    dtx->dtsize = size - 64;
    dtx->buf = eebuf;
    dtx->ctl = (DTX_CTL *)((unsigned int)(eebuf + dtx->dtsize) | 0x20000000);
    dtx->size = size;
    dtx->iopbuf = iopbuf;
    dtx->stat = 0;
    memset(eebuf, 0, dtx->dtsize);
    SyncDCache(dtx->buf, dtx->buf + dtx->dtsize + 63);
    InvalidDCache(dtx->buf, dtx->buf + dtx->dtsize + 63);
    dtx->rcvcbf = dtx_def_rcvcbf;
    dtx->rcvobj = 0;
    dtx->sndcbf = dtx_def_sndcbf;
    dtx->sndobj = 0;
    dtx->used = 1;
    return dtx;
}
