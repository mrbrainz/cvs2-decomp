/* scefs/sceChstat ee-gcc2.9-991111 -O2 -G0 */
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
typedef struct { int sema; int *ret; int size; unsigned int cbit; unsigned char stat[0x40]; unsigned char name[0x400]; } REQ;
extern REQ D_003F5180;

int sceChstat(const unsigned char *name, void *buf, unsigned int cbit) {
    REQ *req = &D_003F5180;
    struct SemaParam sp;
    int ret;
    int sema;
    int ok;
    int i;

    _sceFsWaitS(13);
    if (_fs_init == 0) sceFsInit();
    for (i = 0; i < 0x400 && (req->name[i] = name[i]) != 0; i++)
        ;
    if (i == 0x400) {
        req->name[0x3FF] = 0;
        i = 0x3FF;
    }
    memcpy(req->stat, buf, 0x40);
    req->cbit = cbit;
    sp.maxCount = 1;
    sp.initCount = 0;
    sp.option = 0;
    sema = CreateSema(&sp);
    req->sema = sema;
    req->ret = &ret;
    req->size = 4;
    sceSifWriteBackDCache(&D_003F5180, sizeof(REQ));
    if (sceSifCallRpc(&D_003F6440, 13, 0, &D_003F5180, i + 0x51, D_003F5DC0, 4, 0, 0) < 0) {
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
