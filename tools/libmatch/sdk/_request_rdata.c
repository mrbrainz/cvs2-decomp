/* request/_request_rdata ee-gcc2.9-991111 -O2 -G0 */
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

void _request_rdata(RpcPacket *pkt, RpcSystem *bd)
{
    RpcPacket *r = _sceRpcGetFPacket(bd);

    r->paddr = pkt->paddr;
    r->client = pkt->client;
    r->u.r.arg0 = 0x8000000C;
    isceSifSendCmd(0x80000008, r, 0x40, (void *)pkt->u.r.arg0, pkt->u.r.arg1, (int)pkt->u.r.arg2);
}
