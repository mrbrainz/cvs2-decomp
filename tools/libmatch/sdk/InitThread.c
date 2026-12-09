/* topthread/InitThread ee-gcc2.9-991111 -O2 -G0 */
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
extern char D_003F2A00[0x400];
extern char D_003F7C70[];
extern void topThread(void *);
extern int CreateSema(SemaParam *), DeleteSema(int), CreateThread(ThreadParam *), StartThread(int, void *);
extern int GetThreadId(void), ChangeThreadPriority(int, int);
int InitThread(void)
{
    ThreadParam tp;
    SemaParam sp;

    if (topId > 0) return -1;
    sp.maxCount = 255;
    sp.initCount = 0;
    D_003F2E00 = CreateSema(&sp);
    if (D_003F2E00 < 0) return -1;
    tp.entry = topThread;
    tp.stack = D_003F2A00;
    tp.stackSize = sizeof(D_003F2A00);
    tp.gpReg = D_003F7C70;
    tp.initPriority = 0;
    topId = CreateThread(&tp);
    if (topId < 0) {
        DeleteSema(D_003F2E00);
        return -1;
    }
    D_003F2E08.rd = 0;
    D_003F2E08.wr = 0;
    StartThread(topId, &D_003F2E08);
    ChangeThreadPriority(GetThreadId(), 1);
    return topId;
}
