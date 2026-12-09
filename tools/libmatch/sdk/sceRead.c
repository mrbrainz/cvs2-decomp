/* scefs/sceRead ee-gcc2.9-991111 -O2 -G0 */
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
extern volatile int _sceFs_q[32];
extern IOB D_003F6240[32];
extern sceSifClientData D_003F6440;
extern int D_003F5DC0[];
typedef struct { int sema; int *ret; int size; int fd; void *buf; int nbyte; int pad18; int iobno; } REQ;
extern REQ D_003F5180;
extern char D_003F5E00[];

int sceRead(int fd, void *buf, int nbyte) {
    REQ *req = &D_003F5180;
    struct SemaParam sp;
    int ret;
    int sema;
    int ok;
    IOB *iob;
    int flag;
    int i;

    iob = get_iob(fd);
    _sceFsWaitS(2);
    if (_fs_init == 0) {
        _sceFsSigSema();
        return -1;
    }
    if (iob == 0 || iob->flag == 0) {
        _sceFsSigSema();
        return -9;
    }
    flag = iob->flag;
    req->fd = iob->fd;
    req->buf = buf;
    req->nbyte = nbyte;
    req->iobno = iob - D_003F6240;
    sp.maxCount = 1;
    sp.initCount = 0;
    sp.option = 0;
    sema = CreateSema(&sp);
    req->sema = sema;
    req->ret = &ret;
    req->size = 4;
    if (flag & 0x8000) {
        WaitSema(_fs_fsq_semid);
        for (i = 0; i < 32; i++) {
            if (_sceFs_q[i] == -1) {
                _sceFs_q[i] = req->sema;
                req->sema = -req->sema;
                break;
            }
        }
        SignalSema(_fs_fsq_semid);
    }
    if ((flag & 0x20000000) == 0) sceSifWriteBackDCache(buf, nbyte);
    sceSifWriteBackDCache(D_003F5E00, 0xA4);
    sceSifWriteBackDCache(req, sizeof(REQ));
    if (sceSifCallRpc(&D_003F6440, 2, 0, &D_003F5180, sizeof(REQ), D_003F5DC0, 4, 0, 0) < 0) {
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
    if (flag & 0x8000) {
        DeleteSema(sema);
        return 0;
    }
    WaitSema(sema);
    DeleteSema(sema);
    return ret;
}
