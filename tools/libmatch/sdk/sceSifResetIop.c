/* scesifresetiop/sceSifResetIop ee-gcc2.9-991111 -O2 -G0 */
typedef struct { unsigned int psize:8; unsigned int dsize:24; void *daddr; unsigned int fcode; unsigned int opt; } SifCmdHdr;
typedef struct { SifCmdHdr hdr; int size; int flag; char arg[80]; } ResetPkt __attribute__((aligned(16)));
typedef struct { void *data; unsigned int addr; unsigned int size; unsigned int mode; } SifDma;
extern ResetPkt D_003F6900;
int sceSifGetReg(unsigned int);
int sceSifSetReg(unsigned int, int);
void sceSifStopDma(void);
void sceSifWriteBackDCache(void *, int);
unsigned int sceSifSetDma(SifDma *, int);

int sceSifResetIop(const char *arg, int flag) {
    SifDma dma;
    unsigned int addr;
    int i;

    sceSifStopDma();
    addr = sceSifGetReg(0x80000000);
    D_003F6900.flag = flag;
    for (i = 0; arg[i]; i++) {
        D_003F6900.arg[i] = arg[i];
    }
    D_003F6900.size = i;
    D_003F6900.hdr.daddr = 0;
    D_003F6900.hdr.dsize = 0;
    D_003F6900.hdr.psize = sizeof(ResetPkt);
    D_003F6900.hdr.fcode = 0x80000003;
    dma.data = &D_003F6900;
    dma.addr = addr;
    dma.size = sizeof(ResetPkt);
    dma.mode = 0x44;
    sceSifWriteBackDCache(&D_003F6900, sizeof(ResetPkt));
    sceSifSetReg(4, 0x40000);
    if (sceSifSetDma(&dma, 1) != 0) {
        sceSifSetReg(4, 0x10000);
        sceSifSetReg(4, 0x20000);
        sceSifSetReg(0x80000002, 0);
        sceSifSetReg(0x80000000, 0);
        return 1;
    }
    return 0;
}
