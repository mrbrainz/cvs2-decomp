/* scefs/sceOpen ee-gcc2.9-991111 -O2 -G0 */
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
int _sceFsWaitS(int);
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
typedef char *va_list;
#define va_start(ap, last) \
    (ap = ((va_list)__builtin_next_arg(last) \
           - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8)))
#define va_arg(ap, type) (ap += 8, *(type *)(ap - 8))
typedef struct { int sema; int *ret; int size; int flag; int mode; char name[0x400]; int iobno; } REQ;
extern REQ D_003F5180;

int sceOpen(const char *name, int flag, ...) {
    REQ *req = &D_003F5180;
    struct SemaParam sp;
    int ret;
    int sema;
    int rv;
    IOB *iob;
    va_list ap;
    int mode;
    int i;

    _sceFsWaitS(0);
    if (_fs_init == 0) sceFsInit();
    if (_fs_version() != 0) {
        _sceFsSigSema();
        return -0x10004;
    }
    iob = new_iob();
    if (iob == 0) {
        _sceFsSigSema();
        return -19;
    }
    va_start(ap, flag);
    mode = va_arg(ap, int);
    for (i = 0; i < 0x400 && (req->name[i] = name[i]) != 0; i++)
        ;
    if (i == 0x400) req->name[0x3FF] = 0;
    req->flag = flag & 0x6FFFFFFF;
    req->mode = mode;
    req->iobno = iob - D_003F6240;
    sp.maxCount = 1;
    sp.initCount = 0;
    sp.option = 0;
    sema = CreateSema(&sp);
    req->sema = sema;
    req->ret = &ret;
    req->size = 4;
    if (sceSifCallRpc(&D_003F6440, 0, 0, &D_003F5180, sizeof(REQ), D_003F5DC0, 4, 0, 0) < 0) {
        DeleteSema(sema);
        _sceFsSigSema();
        return -11;
    }
    rv = *(int *)((unsigned int)D_003F5DC0 | 0x20000000);
    _sceFsSigSema();
    if (rv == 0) {
        DeleteSema(sema);
        return -11;
    }
    WaitSema(sema);
    DeleteSema(sema);
    if (ret < 0) {
        WaitSema(_fs_iob_semid);
        iob->flag = 0;
        SignalSema(_fs_iob_semid);
        return ret;
    }
    rv = iob - D_003F6240;
    WaitSema(_fs_iob_semid);
    iob->fd = ret;
    iob->flag |= flag;
    SignalSema(_fs_iob_semid);
    return rv;
}
