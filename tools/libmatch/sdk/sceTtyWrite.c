/* queueinit/sceTtyWrite ee-gcc2.9-991111+as2.96 -O2 -G0 */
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
void sceDeci2Poll(int);
int sceDeci2ReqSend(int, char);
int sceDeci2ExSend(int, void *, unsigned short);
int sceDeci2ExRecv(int, void *, unsigned short);
void sceTtyHandler(int, int, void *);
extern TtyWork D_003F3350;
extern TtyPacket D_003F3380;
extern TtyPacket D_003F34C0;
#define UNCACHED(p) ((TtyPacket *)((unsigned int)(p) | 0x20000000))

int sceTtyWrite(char *buf, int len) {
    TtyPacket *p;
    char *dst;
    int n = 0;
    int i = 0;

    if (D_003F3350.wbusy) return -1;
    DIntr();
    D_003F3350.wbusy = 1;
    D_003F3350.wbuf = p = UNCACHED(&D_003F3380);
    dst = p->buf;
    while (len--) {
        if (*buf == '\n') {
            *dst++ = '\r';
            if (++i >= 0x100) break;
        }
        *dst++ = *buf++;
        i++;
        n++;
        if (i >= 0x100) break;
    }
    D_003F3350.wlen = i + 12;
    p->len = D_003F3350.wlen;
    if (sceDeci2ReqSend(D_003F3350.s, p->dst) < 0) {
        D_003F3350.wbusy = 0;
        EIntr();
        return -1;
    }
    while (D_003F3350.wbusy) sceDeci2Poll(D_003F3350.s);
    EIntr();
    return n;
}
