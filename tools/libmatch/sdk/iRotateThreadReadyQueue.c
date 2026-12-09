/* topthread/iRotateThreadReadyQueue ee-gcc2.9-991111 -O2 -G0 */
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
extern int iSignalSema(int);
int iRotateThreadReadyQueue(int prio)
{
    int wr;

    if (prio < 0 || prio >= 128 || topId == 0) return -1;
    wr = D_003F2E08.wr & 0x1FF;
    D_003F2E08.wr = wr + 1;
    D_003F2E08.req[wr].cmd = 1;
    D_003F2E08.req[wr].arg = prio;
    iSignalSema(D_003F2E00);
    return prio;
}
