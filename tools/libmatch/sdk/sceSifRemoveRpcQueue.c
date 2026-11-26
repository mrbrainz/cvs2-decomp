typedef struct _sif_queue_data {
    int pad[5];
    struct _sif_queue_data *next;
} sceSifQueueData;

struct _sif_rpc_data {
    char pad[0x28];
    sceSifQueueData *queue;
};

extern int DIntr(void);
extern int EIntr(void);
extern struct _sif_rpc_data D_003F5100;

sceSifQueueData *sceSifRemoveRpcQueue(sceSifQueueData *qd) {
    sceSifQueueData *p;

    DIntr();
    p = D_003F5100.queue;
    if (p == qd) {
        D_003F5100.queue = p->next;
    } else {
        while (p != 0) {
            if (p->next == qd) {
                p->next = qd->next;
                break;
            }
            p = p->next;
        }
    }
    EIntr();
    return p;
}
