/* scefs ee-gcc2.9-991111 -O2 -G0 */
struct SemaParam { int currentCount; int maxCount; int initCount; int numWaitThreads; unsigned int attr; unsigned int option; };
typedef struct { int fd; int flag; int pad8; int padC; } IOB;
int CreateSema(struct SemaParam *);
int DeleteSema(int);
int WaitSema(int);
int SignalSema(int);
int sceSifCallRpc(void *cd, unsigned int fno, unsigned int mode, void *sbuf, int ssize, void *rbuf, int rsize, void *efunc, void *para);
int sceFsInit(void);
int _sceFsWaitS(int);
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
int sceDopen(char *name) {
    IOB *iob;
    int fd;

    _sceFsWaitS(9);
    if (_fs_init == 0) {
        sceFsInit();
    }
    _sceFsSigSema();
    iob = new_iob();
    if (iob == 0) {
        return -0x13;
    }
    fd = _sceCallCode(name, 9);
    if (fd < 0) {
        WaitSema(_fs_iob_semid);
        iob->flag = 0;
        SignalSema(_fs_iob_semid);
        return fd;
    }
    WaitSema(_fs_iob_semid);
    iob->fd = fd;
    fd = iob - D_003F6240;
    SignalSema(_fs_iob_semid);
    return fd;
}
