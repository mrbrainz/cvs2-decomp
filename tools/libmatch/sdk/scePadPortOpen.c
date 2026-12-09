/* send/scePadPortOpen ee-gcc2.9-991111 -O2 -G0 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef struct {
    u8 data[0x20];
    u8 unk20[0x10];
    u8 act[4][4];
    u8 comb[4][4];
    u16 mode[4];
    int frame;
    int unk5C;
    int len;
    u8 modeConfig;
    u8 id;
    u8 unk66;
    u8 unk67;
    u8 modeNum;
    u8 modeCur;
    u8 actNum;
    u8 combNum;
    u8 unk6C[4];
    u8 state;
    u8 reqState;
    u8 modeOk;
    u8 unk73[6];
    u8 mask[4];
    u8 unk7D[3];
} PadDma;
typedef struct {
    int count;
    int cmd;
    int len;
    u8 data[0x14];
} PadSend;
typedef struct {
    PadDma *dma;
    PadSend *send;
    PadSend *iop;
    int dmaId;
    int open;
    int unk14;
    int unk18;
} PadPort;
typedef struct { int pad[9]; void *serve; } SifClient;
extern PadPort D_003F6C90[2][4];
extern SifClient D_003F6C40[2];
typedef struct { int cmd; int port; int slot; int result; void *addr; PadSend *iop; int pad[26]; } Req;
extern Req D_003F6F80;
extern int isWarning;
extern int isInit;
PadDma *scePadGetDmaStr(int port, int slot);
int sceSifCallRpc(void *cd, unsigned int fno, unsigned int mode, void *send, int ssize,
                  void *recv, int rsize, void (*func)(void *), void *para);
int sceSifBindRpc(SifClient *, unsigned int, unsigned int);
int scePadSetReqState(int port, int slot, int state);
int printf(const char *, ...);
void *memcpy(void *, const void *, unsigned int);
void *memset(void *, int, unsigned int);

extern char D_003C03A0[], D_003C03D0[];
typedef struct { PadSend s; u8 pad[0x20]; } PadSendBuf;
extern PadSendBuf D_003F6D80[2][4];
int scePadPortOpen(int port, int slot, PadDma *addr)
{
    int i;
    PadDma *dma;
    PadSend *send;

    if ((int)addr & 0x3F) {
        if (isWarning)
            printf(D_003C03A0, addr);
        return 0;
    }
    if (D_003F6C90[port][slot].open == 1) {
        if (isWarning)
            printf(D_003C03D0, port, slot);
        return 0;
    }
    dma = addr;
    for (i = 0; i < 2; i++) {
        dma->frame = 0;
        dma->state = 5;
        dma->reqState = 2;
        dma->unk67 = 0;
        memset(dma->data, 0xFF, 0x20);
        dma->len = 0;
        dma++;
    }
    D_003F6F80.cmd = 1;
    D_003F6F80.port = port;
    D_003F6F80.slot = slot;
    D_003F6F80.addr = addr;
    if (sceSifCallRpc(D_003F6C40, 1, 0, &D_003F6F80, 128, &D_003F6F80, 128, 0, 0) < 0)
        return 0;
    send = &D_003F6D80[port][slot].s;
    D_003F6C90[port][slot].open = 1;
    D_003F6C90[port][slot].iop = D_003F6F80.iop;
    D_003F6C90[port][slot].dma = addr;
    D_003F6C90[port][slot].send = send;
    send->count = 0;
    D_003F6C90[port][slot].dmaId = 0;
    return D_003F6F80.result;
}
