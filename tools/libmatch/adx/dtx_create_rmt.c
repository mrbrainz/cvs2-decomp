/* dtx/dtx_create_rmt ee-gcc2.9-991111 -O2 */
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

int dtx_create_rmt(int id, int eebuf, int iopbuf, int size) {
    D_00550040[0] = id;
    D_00550040[1] = eebuf;
    D_00550040[2] = iopbuf;
    D_00550040[3] = size;
    sceSifCallRpc(&dtx_cd, 2, 0, D_00550040, 16, D_00550140, 4, 0, 0);
    return D_00550140[0];
}
