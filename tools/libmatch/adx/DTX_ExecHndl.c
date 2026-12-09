/* dtx/DTX_ExecHndl ee-gcc2.9-991111 -O2 */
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

int cnt_41;

void DTX_ExecHndl(DTX_OBJ *dtx) {
    cnt_41++;
    if (dtx->stat == 1 && dtx->cnt < dtx->ctl->cnt) {
        InvalidDCache(dtx->buf, dtx->buf + (dtx->dtsize - 1));
        dtx->rcvcbf(dtx->rcvobj, dtx->buf, dtx->dtsize);
        dtx->cnt = dtx->ctl->cnt;
        dtx->stat = 0;
    }
    if (dtx->stat == 0) {
        dtx->sndcbf(dtx->sndobj, dtx->buf, dtx->dtsize);
        dtx->cnt++;
        dtx->ctl->cnt = dtx->cnt;
        SyncDCache(dtx->buf, dtx->buf + dtx->dtsize - 1);
        InvalidDCache(dtx->buf, dtx->buf + dtx->dtsize + 63);
        dtx->dma.src = (unsigned int)dtx->buf & 0xFFFFFFF;
        dtx->dma.dest = dtx->iopbuf;
        dtx->dma.size = dtx->size;
        dtx->dma.attr = 0;
        dtx->dmaid = sceSifSetDma(&dtx->dma, 1);
        dtx->stat = 1;
    }
}
