/* scecd/sceCdInit ee-gcc2.9-991111 -O2 -G0 */
typedef struct { void *paddr; unsigned int pid; int tid; unsigned int mode; } sceSifRpcData;
struct _sif_serve_data;
typedef struct {
    sceSifRpcData rpcd;
    unsigned int command;
    void *buff;
    void *cbuff;
    void (*func)(void *);
    void *para;
    struct _sif_serve_data *serve;
} sceSifClientData;
struct ThreadParam { int status; void *entry, *stack; int stackSize; void *gpReg; int initPriority, currentPriority; unsigned int attr, option; int waitType, waitId, wakeupCount; };
typedef struct { unsigned int lsn; unsigned int size; char name[16]; unsigned char date[8]; unsigned int flag; } sceCdlFILE;
#define UNCACHED(p) ((void *)((unsigned int)(p) | 0x20000000))
extern int SCE_CD_debug;
extern volatile int _sceCd_ncmd_semid;
extern volatile int _sceCd_scmd_semid;
extern int D_003F6990;
extern struct ThreadParam D_003F6998;
void cmd_sem_init(void);
int PollSema(int);
int SignalSema(int);
int scePrintf(const char *, ...);
int ReferThreadStatus(int, struct ThreadParam *);
int sceCdSync(int);
int sceCdSyncS(int);
void sceSifInitRpc(unsigned int);
int sceSifBindRpc(sceSifClientData *, unsigned int, unsigned int);
void sceSifWriteBackDCache(void *, int);
int sceSifCallRpc(sceSifClientData *, unsigned int, unsigned int, void *, int, void *, int, void (*)(void *), void *);

extern sceSifClientData D_003F6BA8;
extern int D_003F6C00;
extern int c_cnt_57;
extern volatile int Init_seq;
extern int _it_bind, _icmd_bind, _sf_bind, _ncmd_bind, _scmd_bind, _scmd_dr_bind;
extern volatile int _sceCd_ee_read_mode;
extern volatile int cb_semid;
extern int _sceCd_scmdrdata[];
extern const char D_003C0228[], D_003C0248[];
int GetThreadId(void);
void cdvd_exit(void);
void PowerOffCB(void);

int sceCdInit(int mode)
{
    int i;
    int ret;
    int r;
    int *rdata;
    int debug;
    int cdvdman;
    int cdvdfsv;

    if (sceCdSyncS(1)) {
        return 0;
    }
    sceSifInitRpc(0);
    D_003F6990 = GetThreadId();
    _sf_bind = -1;
    _ncmd_bind = -1;
    _scmd_bind = -1;
    Init_seq = 1;
    _scmd_dr_bind = -1;
    _it_bind = -1;
    _icmd_bind = -1;
    _sceCd_ee_read_mode = 0;
    c_cnt_57++;
    while (1) {
        r = sceSifBindRpc(&D_003F6BA8, 0x80000592, 0);
        if (r < 0) {
            if (SCE_CD_debug > 0) {
                scePrintf(D_003C0228, r, c_cnt_57);
            }
            i = 0x100000;
            while (i--)
                ;
            continue;
        }
        if (D_003F6BA8.serve != 0) {
            D_003F6C00 = mode;
            _it_bind = 0;
            sceSifWriteBackDCache(&D_003F6C00, 4);
            rdata = _sceCd_scmdrdata;
            if (sceSifCallRpc(&D_003F6BA8, 0, 0, &D_003F6C00, 4, rdata, 16, 0, 0) < 0) {
                Init_seq = 0;
                return 0;
            }
            break;
        }
        i = 0x100000;
        while (i--)
            ;
    }
    cdvdfsv = *(int *)UNCACHED(&rdata[1]);
    cdvdman = *(int *)UNCACHED(&rdata[2]);
    debug = *(int *)UNCACHED(&rdata[3]);
    ret = 1;
    if (debug != 0xFF) {
        if (debug == 0xFE) {
            SCE_CD_debug = 1;
        } else if (cdvdfsv / 256 < 2 || cdvdman / 256 < 2) {
            ret = 2;
        }
    }
    Init_seq = 0;
    switch (mode) {
    case 5:
        if (SCE_CD_debug > 0) {
            scePrintf(D_003C0248);
        }
        cdvd_exit();
        _sceCd_ncmd_semid = -1;
        _sceCd_scmd_semid = -1;
        cb_semid = -1;
        break;
    case 0:
    case 1:
    default:
        cmd_sem_init();
        PowerOffCB();
        break;
    }
    return ret;
}
