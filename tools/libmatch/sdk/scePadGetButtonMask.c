/* send/scePadGetButtonMask ee-gcc2.9-991111 -O2 -G0 */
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
int scePadGetButtonMask(int port, int slot)
{
    PadDma *dma;

    if (D_003F6C90[port][slot].open == 0)
        return 0;
    dma = scePadGetDmaStr(port, slot);
    if (dma->modeOk != 1)
        return 0;
    if (dma->modeinfo[0] < 2)
        return 0;
    if (dma->modeinfo[2] < 2)
        return 0;
    return dma->mask[0] + ((long)dma->mask[1] << 8) + ((long)dma->mask[2] << 16)
         + ((long)dma->mask[3] << 24);
}
