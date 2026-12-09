/* scesifsendcmd/_sceSifSendCmd ee-gcc2.9-991111 -O2 -G0 */
typedef unsigned char u_char;
typedef unsigned int u_int;

typedef struct {
    unsigned int psize : 8;
    unsigned int dsize : 24;
    unsigned int daddr;
    unsigned int fcode;
    unsigned int opt;
} sceSifCmdHdr;

typedef struct {
    sceSifCmdHdr chdr;
    unsigned int data0;
    unsigned int data1;
} sceSifCmdData;

typedef void (*sceSifCmdHandler)(void *p, void *q);

typedef struct {
    sceSifCmdHandler func;
    void *data;
} sceSifCmdHandlerData;

typedef struct {
    void *pbuf;
    void *uncached;
    unsigned int iopbuf;
    sceSifCmdHandlerData *sysbuf;
    int nsys;
    sceSifCmdHandlerData *usrbuf;
    int nusr;
    int *sreg;
} sifCmdWork;

typedef struct {
    unsigned int data;
    unsigned int addr;
    unsigned int size;
    unsigned int mode;
} sceSifDmaData;

extern sifCmdWork D_003F3758;
void sceSifWriteBackDCache(void *addr, int size);
unsigned int sceSifSetDma(sceSifDmaData *sdd, int len);
unsigned int isceSifSetDma(sceSifDmaData *sdd, int len);

unsigned int _sceSifSendCmd(unsigned int cid, int flag, void *pp, int ps, void *src, void *dest, int size) {
    sceSifDmaData dma[2];
    sceSifCmdHdr *hdr = (sceSifCmdHdr *)pp;
    int n;

    if (ps < 16 || ps > 112) {
        return 0;
    }
    n = 0;
    if (size > 0) {
        hdr->dsize = size;
        dma[n].data = (unsigned int)src;
        dma[n].addr = (unsigned int)dest;
        hdr->daddr = (unsigned int)dest;
        dma[n].size = size;
        dma[n].mode = 0;
        n++;
        if (flag & 4) {
            sceSifWriteBackDCache(src, size);
        }
    } else {
        hdr->dsize = 0;
        hdr->daddr = 0;
    }
    dma[n].data = (unsigned int)pp;
    dma[n].addr = D_003F3758.iopbuf;
    dma[n].size = ps;
    hdr->psize = ps;
    dma[n].mode = 0x44;
    hdr->fcode = cid;
    n++;
    sceSifWriteBackDCache(pp, ps);
    if (flag & 1) {
        return isceSifSetDma(dma, n);
    }
    return sceSifSetDma(dma, n);
}
