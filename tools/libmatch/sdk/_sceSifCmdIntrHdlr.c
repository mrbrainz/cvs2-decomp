/* scesifsendcmd/_sceSifCmdIntrHdlr ee-gcc2.9-991111 -O2 -G0 */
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
    unsigned int n;
    unsigned int mode;
} sceSifDmaData;

extern sifCmdWork D_003F3758;
typedef unsigned int u_long128 __attribute__((mode(TI)));
int EIntr(void);
int isceSifSetDChain(void);

static inline void copy_qword(u_long128 *dst, u_long128 *src, int n) {
    int i;

    for (i = 0; i < n; i++) {
        dst[i] = *src++;
    }
}

int _sceSifCmdIntrHdlr(int ca) {
    u_long128 buf[7];
    sifCmdWork *work;
    volatile sceSifCmdHdr *hdr;
    volatile u_char *p;
    sceSifCmdHandler func;
    int n;

    EIntr();
    work = &D_003F3758;
    p = (volatile u_char *)work->pbuf;
    n = *p;
    if (n == 0) {
        return 0;
    }
    n = (n + 15) / 16;
    *p = 0;
    copy_qword(buf, (u_long128 *)p, n);
    isceSifSetDChain();
    hdr = (volatile sceSifCmdHdr *)buf;
    if ((int)hdr->fcode < 0) {
        n = hdr->fcode & 0x7FFFFFFF;
        if (n < work->nsys) {
            func = work->sysbuf[n].func;
            if (func != 0) {
                func(buf, work->sysbuf[n].data);
            }
        }
    } else {
        n = hdr->fcode;
        if (n < work->nusr) {
            func = work->usrbuf[n].func;
            if (func != 0) {
                func(buf, work->usrbuf[n].data);
            }
        }
    }
    __asm__("sync.l; ei");
    return 0;
}
