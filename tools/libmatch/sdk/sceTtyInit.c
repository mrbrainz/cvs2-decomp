/* queueinit/sceTtyInit ee-gcc2.9-991111+as2.96 -O2 -G0 */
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
    volatile unsigned int rlen;
    volatile int wbusy;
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

int sceTtyInit(void) {
    TtyPacket *p;

    FlushCache(0);
    D_003F3350.s = sceDeci2Open(0x210, (void *)&D_003F3350, sceTtyHandler);
    if (D_003F3350.s < 0) return 0;
    D_003F3350.wbusy = 0;
    D_003F3350.wlen = 0;
    D_003F3350.rlen = 0;
    D_003F3350.rbuf = UNCACHED(&D_003F34C0);
    D_003F3350.wbuf = p = UNCACHED(&D_003F3380);
    p->rsvd = 0;
    p->proto = 0x210;
    p->src = 'E';
    p->dst = 'H';
    p->addr = 0;
    D_003F3350.rq = QueueInit(0x100);
    return 1;
}
