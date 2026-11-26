typedef struct _sif_serve_data {
    char pad[0x38];
    struct _sif_serve_data *next;
} sceSifServeData;

typedef struct _sif_queue_data {
    int key;
    int active;
    sceSifServeData *link;
    sceSifServeData *start;
    sceSifServeData *end;
    struct _sif_queue_data *next;
} sceSifQueueData;

extern int DIntr(void);
extern int EIntr(void);

sceSifServeData *sceSifRemoveRpc(sceSifServeData *sd, sceSifQueueData *qd) {
    sceSifServeData *p;

    DIntr();
    p = qd->link;
    if (p == sd) {
        qd->link = p->next;
    } else {
        while (p != 0) {
            if (p->next == sd) {
                p->next = sd->next;
                break;
            }
            p = p->next;
        }
    }
    EIntr();
    return p;
}
