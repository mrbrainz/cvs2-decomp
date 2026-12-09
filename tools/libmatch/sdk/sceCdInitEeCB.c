/* scecd/sceCdInitEeCB ee-gcc2.9-991111 -O2 -G0 */
struct ThreadParam { int status; void (*entry)(void *); void *stack; int stackSize; void *gpReg; int initPriority; int currentPriority; unsigned int attr, option, waitType, waitId, wakeupCount; };
extern struct ThreadParam D_003F6998, D_003F69C8;
extern char D_003F7C70[];
extern int D_003F6990, cb_thid;
int GetThreadId(void);
int ReferThreadStatus(int, struct ThreadParam *);
int CreateThread(struct ThreadParam *);
int StartThread(int, void *);
int ChangeThreadPriority(int, int);
void _Cdvd_cbLoop(void *);

int sceCdInitEeCB(int prio, void *stack, int size) {
    int ret = 1;

    if (cb_thid == 0) {
        D_003F6990 = GetThreadId();
        ReferThreadStatus(D_003F6990, &D_003F6998);
        D_003F69C8.stackSize = size;
        D_003F69C8.gpReg = D_003F7C70;
        D_003F69C8.entry = _Cdvd_cbLoop;
        D_003F69C8.stack = stack;
        D_003F69C8.initPriority = prio;
        cb_thid = CreateThread(&D_003F69C8);
        StartThread(cb_thid, 0);
    } else {
        ChangeThreadPriority(cb_thid, prio);
        ret = 0;
    }
    return ret;
}
