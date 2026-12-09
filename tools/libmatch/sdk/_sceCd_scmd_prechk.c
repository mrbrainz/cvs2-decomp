/* scecd/_sceCd_scmd_prechk ee-gcc2.9-991111 -O2 -G0 */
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

extern sceSifClientData _sceCd_cd_scmd;
extern int _scmd_bind;
extern int scmd_sema_keep_cmd;
extern const char D_003C01E8[], D_003C0210[];

int _sceCd_scmd_prechk(int cmd)
{
    int i;

    cmd_sem_init();
    if (_sceCd_scmd_semid != PollSema(_sceCd_scmd_semid)) {
        if (SCE_CD_debug > 0) {
            scePrintf(D_003C01E8, cmd, scmd_sema_keep_cmd);
        }
        return 0;
    }
    scmd_sema_keep_cmd = cmd;
    ReferThreadStatus(D_003F6990, &D_003F6998);
    if (sceCdSyncS(1)) {
        SignalSema(_sceCd_scmd_semid);
        return 0;
    }
    sceSifInitRpc(0);
    if (_scmd_bind < 0) {
        while (1) {
            if (sceSifBindRpc(&_sceCd_cd_scmd, 0x80000593, 0) < 0) {
                if (SCE_CD_debug > 0) {
                    scePrintf(D_003C0210);
                }
                i = 0x100000;
                while (i--)
                    ;
                continue;
            }
            if (_sceCd_cd_scmd.serve != 0) {
                break;
            }
            i = 0x100000;
            while (i--)
                ;
        }
        _scmd_bind = 0;
    }
    return 1;
}
