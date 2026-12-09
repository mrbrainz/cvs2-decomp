/* scefs/sceWrite ee-gcc2.9-991111 -O2 -G0 */
struct SemaParam { int currentCount; int maxCount; int initCount; int numWaitThreads; unsigned int attr; unsigned int option; };
typedef struct { int fd; int flag; int pad8; int padC; } IOB;
typedef struct { int pad0[9]; void *serve; int pad28[6]; } sceSifClientData;
int CreateSema(struct SemaParam *);
int DeleteSema(int);
int WaitSema(int);
int SignalSema(int);
int sceSifCallRpc(void *cd, unsigned int fno, unsigned int mode, void *sbuf, int ssize, void *rbuf, int rsize, void *efunc, void *para);
void sceSifWriteBackDCache(void *, int);
int _sceFsWaitS(int);
void _sceFsSigSema(void);
IOB *get_iob(int);
extern int _fs_init;
extern int _fs_fsq_semid;
extern volatile int _sceFs_q[32];
extern IOB D_003F6240[32];
extern sceSifClientData D_003F6440;
extern int D_003F5DC0[];
typedef struct { int sema; int *ret; int size; int fd; void *buf; int nbyte; int len; unsigned char data[16]; int iobno; } REQ;
extern REQ D_003F5180;

int sceWrite(int fd, void *buf, int nbyte) {
    REQ *req = &D_003F5180;
    struct SemaParam sp;
    int ret;
    int sema;
    int ok;
    IOB *iob;
    int flag;
    int i;
    int len;
    int j;

    iob = get_iob(fd);
    _sceFsWaitS(3);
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
    req->iobno = iob - D_003F6240;
    req->nbyte = nbyte;
    req->buf = buf;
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
    if (((unsigned int)buf & 0xF) == 0) {
        len = 0;
    } else {
        len = (int)((((unsigned int)buf >> 4) << 4) + 16) - (int)buf;
    }
    if (nbyte < len) len = nbyte;
    if ((flag & 0x20000000) == 0) sceSifWriteBackDCache(buf, nbyte);
    buf = (void *)((unsigned int)buf | 0x20000000);
    req->len = len;
    for (j = 0; j < len; j++) {
        req->data[j] = *((unsigned char *)buf + j);
    }
    if (sceSifCallRpc(&D_003F6440, 3, 0, &D_003F5180, sizeof(REQ), D_003F5DC0, 4, 0, 0) < 0) {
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
