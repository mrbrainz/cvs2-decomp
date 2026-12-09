/* request/sceSifCallRpc ee-gcc2.9-991111 -O2 -G0 */
struct _sif_queue_data;
typedef struct _sif_rpc_packet { int hdr[4]; unsigned int rec_id; void *paddr; unsigned int pid; void *client; union { struct { unsigned int arg0; void * arg1; void *arg2; void * arg3; int arg4; struct _sif_serve_data *serve; } r; int pad[8]; } u; } RpcPacket;
typedef struct _sif_client_data {
    void *paddr;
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

void sceSifWriteBackDCache(void *, int);

int sceSifCallRpc(sceSifClientData *cd, unsigned int fno, unsigned int mode, void *send, int ssize,
                  void *receive, int rsize, void (*end_func)(void *), void *end_para)
{
    struct SemaParam sp;
    RpcPacket *pkt;

    pkt = _sceRpcGetPacket(&D_003F5100);
    if (pkt == 0) {
        return -1;
    }
    cd->para = end_para;
    cd->func = end_func;
    cd->pid = pkt->pid;
    cd->paddr = pkt;
    pkt->paddr = pkt;
    pkt->client = cd;
    pkt->u.r.arg0 = fno;
    pkt->u.r.arg1 = (void *)ssize;
    pkt->u.r.arg2 = receive;
    pkt->u.r.arg3 = (void *)rsize;
    pkt->u.r.serve = cd->serve;
    if (!(mode & 2)) {
        if (send == receive) {
            sceSifWriteBackDCache(send, (ssize < rsize) ? rsize : ssize);
        } else {
            if (ssize > 0) {
                sceSifWriteBackDCache(send, ssize);
            }
            if (rsize > 0) {
                sceSifWriteBackDCache(receive, rsize);
            }
        }
    }
    if (mode & 1) {
        if (end_func == 0) {
            pkt->u.r.arg4 = 0;
        } else {
            pkt->u.r.arg4 = 1;
        }
        cd->tid = -1;
        if (sceSifSendCmd(0x8000000A, pkt, 0x40, send, cd->buff, ssize) != 0) {
            return 0;
        }
        _sceRpcFreePacket(pkt);
        return -2;
    }
    sp.maxCount = 1;
    sp.initCount = 0;
    cd->tid = CreateSema(&sp);
    if (cd->tid < 0) {
        _sceRpcFreePacket(pkt);
        return -3;
    }
    pkt->u.r.arg4 = 1;
    if (sceSifSendCmd(0x8000000A, pkt, 0x40, send, cd->buff, ssize) == 0) {
        DeleteSema(cd->tid);
        _sceRpcFreePacket(pkt);
        return -2;
    }
    WaitSema(cd->tid);
    DeleteSema(cd->tid);
    return 0;
}
