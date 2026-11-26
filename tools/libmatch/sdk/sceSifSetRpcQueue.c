typedef struct _sif_queue_data {
    int key;
    int active;
    void *link;
    void *start;
    void *end;
    struct _sif_queue_data *next;
} sceSifQueueData;

typedef struct {
    char pad[0x28];
    sceSifQueueData *qd;
} sif_global_t;

int DIntr(void);
int EIntr(void);
extern sif_global_t D_003F5100;

void sceSifSetRpcQueue(sceSifQueueData *qd, int key) {
    sceSifQueueData *p;

    DIntr();
    qd->key = key;
    qd->active = 0;
    qd->link = 0;
    qd->start = 0;
    qd->end = 0;
    qd->next = 0;
    if (D_003F5100.qd == 0) {
        D_003F5100.qd = qd;
    } else {
        for (p = D_003F5100.qd; p->next != 0; p = p->next)
            ;
        p->next = qd;
    }
    EIntr();
}
