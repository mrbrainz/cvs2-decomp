/* send/scePadRead ee-gcc2.9-991111 -O2 -G0 */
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
void *memcpy(void *dst, const void *src, unsigned int n);

int scePadRead(int port, int slot, u8 *rdata)
{
    PadDma *dma;

    if (D_003F6C90[port][slot].open == 0)
        return 0;
    dma = scePadGetDmaStr(port, slot);
    memcpy(rdata, dma, dma->len);
    return dma->len;
}
