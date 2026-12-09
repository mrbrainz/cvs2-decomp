/* request/_request_call ee-gcc2.9-991111 -O2 -G0 */
struct _sif_queue_data;
typedef struct _sif_rpc_packet {
    int hdr[4];
    unsigned int rec_id;
    struct _sif_rpc_packet *paddr;
    int pid;
    struct _sif_client_data *client;
    union {
        struct {
            unsigned int arg0;
            void *arg1;
            void *arg2;
            void *arg3;
            int arg4;
            struct _sif_serve_data *serve;
        } r;
        int pad[8];
    } u;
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
    struct _sif_serve_data *link;
    struct _sif_serve_data *start;
    struct _sif_serve_data *end;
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

int iWakeupThread(int);

void _request_call(RpcPacket *pkt)
{
    sceSifServeData *sd = pkt->u.r.serve;
    sceSifQueueData *qd = sd->base;

    if (qd->start == 0) {
        qd->start = sd;
        qd->end = sd;
    } else {
        qd->end->next = sd;
        qd->end = sd;
    }
    sd->paddr = pkt->paddr;
    sd->client = pkt->client;
    sd->fno = pkt->u.r.arg0;
    sd->size = (int)pkt->u.r.arg1;
    sd->receive = pkt->u.r.arg2;
    sd->rsize = (int)pkt->u.r.arg3;
    sd->rmode = pkt->u.r.arg4;
    sd->rid = pkt->rec_id;
    if (qd->key >= 0 && qd->active == 0)
        iWakeupThread(qd->key);
}
