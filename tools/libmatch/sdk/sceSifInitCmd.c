/* scesifsendcmd/sceSifInitCmd ee-gcc2.9-991111 -O2 -G0 */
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
    unsigned int pbuf;
    unsigned int uncached;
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
extern int _cmd_init_check;
extern int D_003F3754;
extern char D_003F3680[];
extern char D_003F3700[];
extern sceSifCmdData D_003F3740;
extern sceSifCmdHandlerData D_003F3780[32];
extern int D_003F3880[32];
int DIntr(void);
int EIntr(void);
void FlushCache(int op);
int sceSifSetDChain(void);
int AddDmacHandler(int cause, int (*func)(int), int next);
int EnableDmac(int cause);
unsigned int sceSifGetReg(unsigned int reg);
unsigned int sceSifSetReg(unsigned int reg, unsigned int val);
unsigned int sceSifSendCmd(unsigned int cid, void *pp, int ps, void *src, void *dest, int size);
void _change_addr(void *p, void *q);
void _set_sreg(void *p, void *q);
int _sceSifCmdIntrHdlr(int ca);

void sceSifInitCmd(void) {
    int i;
    unsigned int addr;

    DIntr();
    if (_cmd_init_check != 0) {
        EIntr();
        return;
    }
    _cmd_init_check = 1;
    D_003F3758.pbuf = ((unsigned int)D_003F3680 | 0x20000000);
    D_003F3758.uncached = ((unsigned int)D_003F3700 | 0x20000000);
    D_003F3758.iopbuf = 0;
    D_003F3758.sysbuf = D_003F3780;
    D_003F3758.nsys = 32;
    D_003F3758.usrbuf = 0;
    D_003F3758.nusr = 0;
    D_003F3758.sreg = D_003F3880;
    for (i = 0; i < 32; i++) {
        D_003F3780[i].func = 0;
        D_003F3780[i].data = 0;
    }
    for (i = 0; i < 32; i++) {
        D_003F3880[i] = 0;
    }
    D_003F3780[0].func = _change_addr;
    D_003F3780[0].data = &D_003F3758;
    D_003F3780[1].func = _set_sreg;
    D_003F3780[1].data = &D_003F3758;
    EIntr();
    FlushCache(0);
    if (*(volatile unsigned int *)0x1000E010 & 0x20) {
        *(volatile unsigned int *)0x1000E010 = 0x20;
    }
    if (!(*(volatile unsigned int *)0x1000C000 & 0x100)) {
        sceSifSetDChain();
    }
    D_003F3754 = AddDmacHandler(5, _sceSifCmdIntrHdlr, 0);
    EnableDmac(5);
    addr = sceSifGetReg(0x80000000);
    D_003F3758.iopbuf = addr;
    if (addr != 0) {
        D_003F3740.data0 = (unsigned int)D_003F3680;
        sceSifSendCmd(0x80000000, &D_003F3740, 0x14, 0, 0, 0);
        return;
    }
    while (!(sceSifGetReg(4) & 0x20000)) {
    }
    D_003F3758.iopbuf = sceSifGetReg(2);
    sceSifSetReg(0x80000000, D_003F3758.iopbuf);
    sceSifSetReg(0x80000001, (unsigned int)&D_003F3758);
    D_003F3740.chdr.opt = 0;
    D_003F3740.data0 = (unsigned int)D_003F3680;
    sceSifSendCmd(0x80000002, &D_003F3740, 0x14, 0, 0, 0);
}
