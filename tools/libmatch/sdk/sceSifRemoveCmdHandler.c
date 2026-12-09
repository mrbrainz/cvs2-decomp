/* scesifsendcmd/sceSifRemoveCmdHandler ee-gcc2.9-991111 -O2 -G0 */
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

void sceSifRemoveCmdHandler(unsigned int cid) {
    if ((int)cid < 0) {
        D_003F3758.sysbuf[cid & 0x7FFFFFFF].func = 0;
    } else {
        D_003F3758.usrbuf[cid].func = 0;
    }
}
