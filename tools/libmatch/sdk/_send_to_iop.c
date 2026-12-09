/* send/_send_to_iop ee-gcc2.9-991111 -O2 -G0 */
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

typedef struct { void *data; void *addr; int size; int mode; } SifDmaData;
extern char D_003C0308[];
int sceSifDmaStat(int id);
int sceSifSetDma(SifDmaData *, int);
void SyncDCache(void *, void *);
void _send_to_iop(int port, int slot)
{
    SifDmaData sd[16];
    PadSend *send;
    PadSend *iop;
    int id;

    send = D_003F6C90[port][slot].send;
    if (sceSifDmaStat(D_003F6C90[port][slot].dmaId) >= 0) {
        if (isWarning)
            printf(D_003C0308);
        return;
    }
    send->count++;
    iop = &D_003F6C90[port][slot].iop[send->count & 1];
    SyncDCache(send, send + 1);
    sd[0].data = send;
    sd[0].addr = iop;
    sd[0].size = 0x20;
    sd[0].mode = 0;
    id = sceSifSetDma(sd, 1);
    if (id == 0) {
        if (isWarning)
            printf(D_003C0308);
    }
    D_003F6C90[port][slot].dmaId = id;
}
