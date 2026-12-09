/* scecd/sceCdDelayThread ee-gcc2.9-991111 -O2 -G0 */
struct SemaParam { int currentCount, maxCount, initCount, numWaitThreads; unsigned int attr, option; };
int CreateSema(struct SemaParam *);
int WaitSema(int);
int DeleteSema(int);
int iSignalSema(int);
int SignalSema(int);
int SetAlarm(unsigned short, void (*)(int, unsigned short, void *), void *);
void CB_DelayTh(int, unsigned short, void *);

void sceCdDelayThread(unsigned short time) {
    struct SemaParam sp;
    int sema;

    sp.maxCount = 1;
    sp.initCount = 0;
    sp.option = 0;
    sema = CreateSema(&sp);
    SetAlarm(time, CB_DelayTh, (void *)sema);
    WaitSema(sema);
    DeleteSema(sema);
}
