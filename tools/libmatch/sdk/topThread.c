/* topthread/topThread ee-gcc2.9-991111 -O2 -G0 */
typedef struct {
    int count, maxCount, initCount, numWaitThreads;
    unsigned int attr, option;
} SemaParam;
typedef struct {
    int status;
    void (*entry)(void *);
    void *stack;
    int stackSize;
    void *gpReg;
    int initPriority;
    int currentPriority;
    unsigned int attr, option;
    int waitType, waitId, wakeupCount;
} ThreadParam;
typedef struct {
    int rd;
    int wr;
    struct { unsigned char cmd, arg; } req[512];
} TopQueue;
extern int topId;
extern int D_003F2E00;
extern TopQueue D_003F2E08;
extern int WaitSema(int), WakeupThread(int), RotateThreadReadyQueue(int), SuspendThread(int);
extern int kprintf(const char *, ...);
extern const char D_003BFE48[];
void topThread(void *arg)
{
    TopQueue *q = arg;
    int rd;

    while (1) {
        WaitSema(D_003F2E00);
        rd = q->rd & 0x1FF;
        q->rd = rd + 1;
        switch (q->req[rd].cmd) {
        case 0:
            WakeupThread(q->req[rd].arg);
            break;
        case 1:
            RotateThreadReadyQueue(q->req[rd].arg);
            break;
        case 2:
            SuspendThread(q->req[rd].arg);
            break;
        default:
            kprintf(D_003BFE48);
            break;
        }
    }
}
