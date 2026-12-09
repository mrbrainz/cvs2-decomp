/* scesifsendcmd/isceSifSendCmd ee-gcc2.9-991111 -O2 -G0 */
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

unsigned int _sceSifSendCmd(unsigned int cid, int flag, void *pp, int ps, void *src, void *dest, int size);

unsigned int isceSifSendCmd(unsigned int cid, void *pp, int ps, void *src, void *dest, int size) {
    return _sceSifSendCmd(cid, 1, pp, ps, src, dest, size);
}
