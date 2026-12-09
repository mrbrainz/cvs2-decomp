/* queueinit/sceTtyRead ee-gcc2.9-991111 -O2 -G0 */
typedef struct { int max; volatile int count; char *head; char *tail; char buf[1]; } Queue;
typedef struct {
    unsigned short len, rsvd, proto;
    char src, dst;
    unsigned int addr;
    char buf[0x100];
} TtyPacket;
typedef struct {
    volatile int s;
    volatile unsigned int wlen;
    unsigned int rlen;
    int wbusy;
    TtyPacket *wbuf;
    TtyPacket *rbuf;
    Queue *rq;
} TtyWork;
int FlushCache(int);
int DIntr(void);
int EIntr(void);
int kprintf(const char *, ...);
Queue *QueueInit(int);
void QueuePeekReadDone(Queue *);
void QueuePeekWriteDone(Queue *);
int sceDeci2Open(unsigned short, void *, void (*)(int, int, void *));
int sceDeci2Poll(int);
int sceDeci2ReqSend(int, char);
int sceDeci2ExSend(int, void *, unsigned short);
int sceDeci2ExRecv(int, void *, unsigned short);
void sceTtyHandler(int, int, void *);
extern TtyWork D_003F3350;
extern TtyPacket D_003F3380;
extern TtyPacket D_003F34C0;
#define UNCACHED(p) ((TtyPacket *)((unsigned int)(p) | 0x20000000))

int sceTtyRead(char *buf, int len) {
    int i;

    for (i = 0; i < len; i++) {
        while (D_003F3350.rq->count == 0)
            ;
        buf[i] = *D_003F3350.rq->head;
        QueuePeekReadDone(D_003F3350.rq);
        if (buf[i] == '\n' || buf[i] == '\r') return i + 1;
    }
    return i;
}
