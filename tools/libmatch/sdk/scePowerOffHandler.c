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
typedef struct { void *func; void *arg; } POFF;
extern POFF D_003F64C0;
void *scePowerOffHandler(void *func, void *arg) {
    POFF *p = &D_003F64C0;
    void *old;

    _sceFsWaitS(0x1B);
    if (_fs_init == 0) {
        sceFsInit();
    }
    DIntr();
    old = p->func;
    p->arg = arg;
    p->func = func;
    EIntr();
    _sceFsSigSema();
    return old;
}
