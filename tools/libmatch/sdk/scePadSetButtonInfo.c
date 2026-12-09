/* send/scePadSetButtonInfo ee-gcc2.9-991111 -O2 -G0 */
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
extern int D_003F6C40[];
extern int D_003F6F80[32];
int sceSifCallRpc(void *cd, unsigned int fno, unsigned int mode, void *send, int ssize,
                  void *recv, int rsize, void (*func)(void *), void *para);
int scePadSetReqState(int port, int slot, int state);

int scePadSetButtonInfo(int port, int slot, int info)
{
    D_003F6F80[0] = 10;
    D_003F6F80[1] = port;
    D_003F6F80[2] = slot;
    D_003F6F80[3] = info;
    if (sceSifCallRpc(D_003F6C40, 1, 0, D_003F6F80, 128, D_003F6F80, 128, 0, 0) < 0)
        return 0;
    if (D_003F6F80[4] == 1)
        scePadSetReqState(port, slot, 2);
    return D_003F6F80[4];
}
