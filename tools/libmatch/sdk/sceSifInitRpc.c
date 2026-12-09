/* request/sceSifInitRpc ee-gcc2.9-991111 -O2 -G0 */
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

extern int _sceSifInitCheck;
extern RpcPacket D_003F3900[32];
extern RpcPacket D_003F4100[32];
extern RpcPacket D_003F4900[32];
void sceSifInitCmd(void);
void sceSifAddCmdHandler(unsigned int, void *, void *);
int sceSifGetReg(unsigned int);
int sceSifSetReg(unsigned int, int);
int sceSifGetSreg(int);
void _request_end(RpcPacket *, RpcSystem *);
void _request_bind(RpcPacket *, RpcSystem *);
void _request_call(RpcPacket *, RpcSystem *);
void _request_rdata(RpcPacket *, RpcSystem *);
#define UNCACHED(p) ((RpcPacket *)((unsigned int)(p) | 0x20000000))

void sceSifInitRpc(unsigned int mode)
{
    RpcPacket *pkt;

    DIntr();
    if (_sceSifInitCheck) {
        EIntr();
    } else {
        _sceSifInitCheck = 1;
        EIntr();
        sceSifInitCmd();
        DIntr();
        D_003F5100.pkt_table = UNCACHED(D_003F3900);
        D_003F5100.pkt_len = 32;
        D_003F5100.unkC = 0;
        D_003F5100.unk10 = 0;
        D_003F5100.rdata_table = UNCACHED(D_003F4100);
        D_003F5100.rdata_len = 32;
        D_003F5100.client_table = UNCACHED(D_003F4900);
        D_003F5100.client_len = 32;
        D_003F5100.rdata_idx = 0;
        D_003F5100.pid = 1;
        sceSifAddCmdHandler(0x80000008, _request_end, &D_003F5100);
        sceSifAddCmdHandler(0x80000009, _request_bind, &D_003F5100);
        sceSifAddCmdHandler(0x8000000A, _request_call, &D_003F5100);
        sceSifAddCmdHandler(0x8000000C, _request_rdata, &D_003F5100);
        EIntr();
        if (sceSifGetReg(0x80000002) == 0) {
            pkt = &D_003F3900[1];
            pkt->hdr[3] = 1;
            sceSifSendCmd(0x80000002, pkt, 0x10, 0, 0, 0);
            while (sceSifGetSreg(0) == 0)
                ;
            sceSifSetReg(0x80000002, 1);
        }
    }
}
