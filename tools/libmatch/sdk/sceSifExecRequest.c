/* request/sceSifExecRequest ee-gcc2.9-991111 -O2 -G0 */
struct _sif_queue_data;
typedef struct _sif_rpc_packet {
    int hdr[4];
    unsigned int rec_id;
    struct _sif_rpc_packet *paddr;
    int pid;
    struct _sif_client_data *client;
    unsigned int arg0;
    void *arg1;
    void *arg2;
    void *arg3;
    int arg4;
    struct _sif_serve_data *serve;
    int pad[2];
} RpcPacket;
typedef struct _sif_client_data {
    RpcPacket *paddr;
    int pid;
    int tid;
    int mode;
    int command;
    void *buff;
    void *cbuff;
    void (*func)(void *);
    void *para;
    struct _sif_serve_data *serve;
} sceSifClientData;
typedef struct _sif_serve_data {
    unsigned int command;
    void *(*func)(unsigned int, void *, int);
    void *buff;
    int size;
    void *cfunc;
    void *cbuff;
    int size2;
    sceSifClientData *client;
    RpcPacket *paddr;
    unsigned int fno;
    void *receive;
    int rsize;
    int rmode;
    unsigned int rid;
    struct _sif_serve_data *link;
    struct _sif_serve_data *next;
    struct _sif_queue_data *base;
} sceSifServeData;
typedef struct _sif_queue_data {
    int key;
    int active;
    sceSifServeData *link;
    sceSifServeData *start;
    sceSifServeData *end;
    struct _sif_queue_data *next;
} sceSifQueueData;
typedef struct {
    int pid;
    RpcPacket *pkt_table;
    int pkt_len;
    int unkC;
    int unk10;
    RpcPacket *rdata_table;
    int rdata_len;
    RpcPacket *client_table;
    int client_len;
    int rdata_idx;
    sceSifQueueData *active_queue;
} RpcSystem;
struct SemaParam { int currentCount, maxCount, initCount, numWaitThreads; unsigned int attr, option; };
extern RpcSystem D_003F5100;
int DIntr(void);
int EIntr(void);
RpcPacket *_sceRpcGetPacket(RpcSystem *);
RpcPacket *_sceRpcGetFPacket(RpcSystem *);
RpcPacket *_sceRpcGetFPacket2(RpcSystem *, int);
void _sceRpcFreePacket(RpcPacket *);
unsigned int sceSifSendCmd(unsigned int, void *, int, void *, void *, int);
unsigned int isceSifSendCmd(unsigned int, void *, int, void *, void *, int);
int CreateSema(struct SemaParam *);
int DeleteSema(int);
int WaitSema(int);

typedef struct {
    unsigned int data;
    unsigned int addr;
    unsigned int size;
    unsigned int mode;
} sceSifDmaData;
void sceSifWriteBackDCache(void *, int);
unsigned int sceSifSetDma(sceSifDmaData *, int);

void sceSifExecRequest(sceSifServeData *sd)
{
    sceSifDmaData dma[2];
    RpcPacket *pkt;
    void *ret;
    unsigned int id;
    int size, n, i;

    size = 0;
    ret = sd->func(sd->fno, sd->buff, sd->size);
    if (ret)
        size = sd->rsize;
    if (sd->size > 0)
        sceSifWriteBackDCache(sd->buff, sd->size);
    if (size > 0)
        sceSifWriteBackDCache(ret, size);
    DIntr();
    if (sd->rid & 4)
        pkt = _sceRpcGetFPacket2(&D_003F5100, sd->rid >> 16);
    else
        pkt = _sceRpcGetFPacket(&D_003F5100);
    EIntr();
    pkt->arg0 = 0x8000000A;
    pkt->client = sd->client;
    if (sd->rmode) {
        while (sceSifSendCmd(0x80000008, pkt, 0x40, ret, sd->receive, size) == 0)
            ;
    } else {
        pkt->pid = 0;
        pkt->rec_id = 0;
        n = 0;
        if (size > 0) {
            dma[n].data = (unsigned int)ret;
            dma[n].addr = (unsigned int)sd->receive;
            dma[n].size = size;
            dma[n].mode = 0;
            n++;
        }
        dma[n].data = (unsigned int)pkt;
        dma[n].addr = (unsigned int)sd->paddr;
        dma[n].size = 0x40;
        dma[n].mode = 0;
        n++;
        do {
            id = sceSifSetDma(dma, n);
            if (id == 0) {
                i = 0x100000;
                while (i--)
                    ;
            }
        } while (id == 0);
    }
}
