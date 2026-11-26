/* request/sceSifGetNextRequest — ee-gcc2.9-991111 -O2 -G0 */
typedef struct _sceSifServeData {
    char pad[0x3C];
    struct _sceSifServeData *next;
} sceSifServeData;

typedef struct _sceSifQueueData {
    int key;
    int active;
    sceSifServeData *link;
    sceSifServeData *start;
    sceSifServeData *end;
    struct _sceSifQueueData *next;
} sceSifQueueData;

int DIntr(void);
int EIntr(void);

sceSifServeData *sceSifGetNextRequest(sceSifQueueData *qd) {
    sceSifServeData *sd;

    DIntr();
    sd = qd->start;
    if (sd == 0) {
        qd->active = 0;
    } else {
        qd->active = 1;
        qd->start = sd->next;
    }
    EIntr();
    return sd;
}
