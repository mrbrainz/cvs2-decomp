/* send/scePadGetDmaStr ee-gcc2.9-991111 -O2 -G0 */
typedef unsigned char u8;
typedef struct {
    u8 data[0x58];
    int frame;
    int unk5C;
    int len;
    u8 modeinfo[12];
    u8 state;
    u8 reqState;
    u8 modeOk;
    u8 unk73[6];
    u8 mask[4];
    u8 unk7D[3];
} PadDma;
typedef struct {
    int unk0;
    int cmd;
    int len;
    u8 data[0x20];
} PadSend;
typedef struct {
    PadDma *dma;
    PadSend *send;
    int unk8;
    int unkC;
    int open;
    int unk14;
    int unk18;
} PadPort;
extern PadPort D_003F6C90[2][4];
PadDma *scePadGetDmaStr(int port, int slot);
void SyncDCache(void *start, void *end);

PadDma *scePadGetDmaStr(int port, int slot)
{
    PadDma *dma = D_003F6C90[port][slot].dma;
    int i;

    SyncDCache(dma, dma + 2);
    if (dma[0].frame < dma[1].frame)
        i = 1;
    else
        i = 0;
    return &dma[i];
}
