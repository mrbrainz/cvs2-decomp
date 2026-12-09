/* scefs/sceFormat ee-gcc2.9-991111 -O2 -G0 */
struct SemaParam { int currentCount; int maxCount; int initCount; int numWaitThreads; unsigned int attr; unsigned int option; };
typedef struct { int fd; int flag; int pad8; int padC; } IOB;
typedef struct { int pad0[9]; void *serve; int pad28[6]; } sceSifClientData;
int CreateSema(struct SemaParam *);
int DeleteSema(int);
int WaitSema(int);
int SignalSema(int);
int sceSifCallRpc(void *cd, unsigned int fno, unsigned int mode, void *sbuf, int ssize, void *rbuf, int rsize, void *efunc, void *para);
void sceSifWriteBackDCache(void *, int);
int sceFsInit(void);
void _sceFsWaitS(int);
void _sceFsSigSema(void);
void _sceFsIobSemaMK(void);
IOB *get_iob(int);
IOB *new_iob(void);
int _fs_version(void);
int DIntr(void);
int EIntr(void);
void *memcpy(void *, const void *, unsigned int);
extern int _fs_iob_semid;
extern int _fs_init;
extern int _fs_fsq_semid;
extern int _sceFs_q[32];
extern IOB D_003F6240[32];
extern sceSifClientData D_003F6440;
extern int D_003F5DC0[];
typedef struct { int sema; int *ret; int size; char dev[0x400]; char blkdev[0x400]; char arg[0x400]; int arglen; } REQ;
extern REQ D_003F5180;

int sceFormat(const char *dev, const char *blkdev, const char *arg, int arglen) {
    REQ *req = &D_003F5180;
    struct SemaParam sp;
    int ret;
    int sema;
    int ok;
    int i;

    _sceFsWaitS(14);
    if (_fs_init == 0) sceFsInit();
    for (i = 0; i < 0x400 && (req->dev[i] = dev[i]) != 0; i++)
        ;
    if (i == 0x400) req->dev[0x3FF] = 0;
    if (blkdev == 0) {
        req->blkdev[0] = 0;
    } else {
        for (i = 0; i < 0x400 && (req->blkdev[i] = blkdev[i]) != 0; i++)
            ;
        if (i == 0x400) req->blkdev[0x3FF] = 0;
    }
    if (arglen > 0x400) {
        _sceFsSigSema();
        return -7;
    }
    for (i = 0; i < arglen; i++) req->arg[i] = arg[i];
    req->arglen = arglen;
    sp.maxCount = 1;
    sp.initCount = 0;
    sp.option = 0;
    sema = CreateSema(&sp);
    req->sema = sema;
    req->ret = &ret;
    req->size = 4;
    sceSifWriteBackDCache(&D_003F5180, sizeof(REQ));
    if (sceSifCallRpc(&D_003F6440, 14, 0, &D_003F5180, sizeof(REQ), D_003F5DC0, 4, 0, 0) < 0) {
        DeleteSema(sema);
        _sceFsSigSema();
        return -11;
    }
    ok = *(int *)((unsigned int)D_003F5DC0 | 0x20000000);
    _sceFsSigSema();
    if (ok == 0) {
        DeleteSema(sema);
        return -11;
    }
    WaitSema(sema);
    DeleteSema(sema);
    return ret;
}
