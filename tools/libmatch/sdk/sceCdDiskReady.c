/* scecd/sceCdDiskReady ee-gcc2.9-991111 -O2 -G0 */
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

extern sceSifClientData D_003F6BD0;
extern int D_003F6C10;
extern int _scmd_dr_bind;
extern int _sceCd_scmdrdata[];
extern const char D_003C0258[], D_003C0268[], D_003C0288[];

int sceCdDiskReady(int mode)
{
    int i;
    int ret;

    if (SCE_CD_debug > 0) {
        scePrintf(D_003C0258);
    }
    cmd_sem_init();
    if (_sceCd_scmd_semid != PollSema(_sceCd_scmd_semid)) {
        return 6;
    }
    if (sceCdSyncS(1)) {
        SignalSema(_sceCd_scmd_semid);
        if (mode == 8) {
            return -1;
        }
        return 6;
    }
    sceSifInitRpc(0);
    if (_scmd_dr_bind < 0) {
        while (1) {
            if (sceSifBindRpc(&D_003F6BD0, 0x8000059A, 0) < 0) {
                if (SCE_CD_debug > 0) {
                    scePrintf(D_003C0268);
                }
                i = 0x100000;
                while (i--)
                    ;
                continue;
            }
            if (D_003F6BD0.serve != 0) {
                _scmd_dr_bind = 0;
                break;
            }
            i = 0x100000;
            while (i--)
                ;
        }
    }
    D_003F6C10 = mode;
    sceSifWriteBackDCache(&D_003F6C10, 4);
    if (sceSifCallRpc(&D_003F6BD0, 0, 0, &D_003F6C10, 4, _sceCd_scmdrdata, 4, 0, 0) < 0) {
        SignalSema(_sceCd_scmd_semid);
        if (mode == 8) {
            return -1;
        }
        return 6;
    }
    if (SCE_CD_debug > 0) {
        scePrintf(D_003C0288);
    }
    ret = *(int *)UNCACHED(_sceCd_scmdrdata);
    SignalSema(_sceCd_scmd_semid);
    return ret;
}
