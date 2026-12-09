/* send/scePadInfoMode ee-gcc2.9-991111 -O2 -G0 */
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
extern int D_003F6F80[32];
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

int scePadInfoMode(int port, int slot, int term, int offs)
{
    PadDma *dma;

    if (D_003F6C90[port][slot].open == 0)
        return 0;
    dma = scePadGetDmaStr(port, slot);
    if (dma->modeOk != 1)
        return 0;
    if (dma->reqState == 2)
        return 0;
    switch (term) {
    case 1:
        if (dma->id == 0xF3)
            return 0;
        return dma->id >> 4;
    case 2:
        if (dma->modeConfig == 1)
            return 0;
        return dma->mode[dma->modeCur];
    case 3:
        if (dma->modeConfig == 1)
            return 0;
        return dma->modeCur;
    case 4:
        if (dma->modeConfig == 1)
            return 0;
        if (offs == -1)
            return dma->modeNum;
        if (offs < dma->modeNum)
            return dma->mode[offs];
        return 0;
    }
    return 0;
}
