/* queueinit/sceTtyHandler ee-gcc2.9-991111+as2.96 -O2 -G0 */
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

extern const char D_003BFE70[];
extern const char D_003BFE98[];
extern const char D_003BFEB0[];
extern const char D_003BFEC8[];

void sceTtyHandler(int event, int param, void *opt) {
    TtyWork *w = opt;
    TtyPacket *p;
    int n;
    int ret;

    switch (event) {
    case 1:
    case 2:
        if (param) {
            if (w->rlen + param > 0x140) kprintf(D_003BFE70);
            n = sceDeci2ExRecv(w->s, (char *)w->rbuf + w->rlen, param);
            if (n < 0) kprintf(D_003BFE98);
            w->rlen += n;
        } else {
            p = w->rbuf;
            for (n = 12; n < p->len; n++) {
                *w->rq->tail = ((char *)w->rbuf)[n];
                QueuePeekWriteDone(w->rq);
            }
            w->rlen = 0;
        }
        break;
    case 3:
        ret = sceDeci2ExSend(w->s, w->wbuf, w->wlen);
        if (ret < 0) {
            kprintf(D_003BFEB0, ret);
            w->wbusy = 0;
        } else {
            w->wbuf = (TtyPacket *)((char *)w->wbuf + ret);
            w->wlen -= ret;
        }
        break;
    case 4:
        if (w->wlen) kprintf(D_003BFEC8, w->wlen);
        w->wbusy = 0;
        break;
    }
}
