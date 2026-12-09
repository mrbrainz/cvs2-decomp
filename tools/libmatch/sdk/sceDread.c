/* scefs ee-gcc2.9-991111 -O2 -G0 */
struct SemaParam { int currentCount; int maxCount; int initCount; int numWaitThreads; unsigned int attr; unsigned int option; };
typedef struct { int fd; int flag; int pad8; int padC; } IOB;
int CreateSema(struct SemaParam *);
int DeleteSema(int);
int WaitSema(int);
int SignalSema(int);
int sceSifCallRpc(void *cd, unsigned int fno, unsigned int mode, void *sbuf, int ssize, void *rbuf, int rsize, void *efunc, void *para);
int sceFsInit(void);
void _sceFsWaitS(int);
void _sceFsSigSema(void);
void _sceFsIobSemaMK(void);
int _sceCallCode(char *, int);
IOB *get_iob(int);
IOB *new_iob(void);
int DIntr(void);
int EIntr(void);
extern int _fs_semid;
extern int _fs_iob_semid;
extern int _fs_fsq_semid;
extern int _fs_init;
extern IOB D_003F6240[32];
extern char D_003F6440[];
extern int D_003F5DC0[];
typedef struct { int sema; int *ret; int size; int fd; void *buf; int pad[3]; } REQ;
extern REQ D_003F5180;
int sceDread(int fd, void *buf) {
    REQ *req = &D_003F5180;
    struct SemaParam sp;
    int ret;
    IOB *iob;
    int sema;
    int ok;

    iob = get_iob(fd);
    _sceFsWaitS(0xB);
    if (_fs_init == 0) {
        _sceFsSigSema();
        return -1;
    }
    if (iob == 0 || iob->flag == 0) {
        _sceFsSigSema();
        return -9;
    }
    req->fd = iob->fd;
    req->buf = buf;
    sp.maxCount = 1;
    sp.initCount = 0;
    sp.option = 0;
    sema = CreateSema(&sp);
    req->sema = sema;
    req->ret = &ret;
    req->size = 4;
    if (sceSifCallRpc(D_003F6440, 0xB, 0, req, 0x20, D_003F5DC0, 4, 0, 0) < 0) {
        WaitSema(sema);
        _sceFsSigSema();
        return -0xB;
    }
    ok = *(int *)((unsigned int)D_003F5DC0 | 0x20000000);
    _sceFsSigSema();
    if (ok == 0) {
        DeleteSema(sema);
        return -0xB;
    }
    WaitSema(sema);
    DeleteSema(sema);
    return ret;
}
