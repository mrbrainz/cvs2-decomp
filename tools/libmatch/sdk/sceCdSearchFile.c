/* scecd/sceCdSearchFile ee-gcc2.9-991111 -O2 -G0 */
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
void scePrintf(const char *, ...);
int ReferThreadStatus(int, struct ThreadParam *);
int sceCdSync(int);
int sceCdSyncS(int);
void sceSifInitRpc(unsigned int);
int sceSifBindRpc(sceSifClientData *, unsigned int, unsigned int);
void sceSifWriteBackDCache(void *, int);
int sceSifCallRpc(sceSifClientData *, unsigned int, unsigned int, void *, int, void *, int, void (*)(void *), void *);

typedef struct {
    sceCdlFILE fp;
    char name[256];
    void *addr;
} SearchData;
extern sceSifClientData D_003F6B80;
extern SearchData D_003F6A00;
extern int D_003F6B40[];
extern int _sf_bind;
extern int ncmd_sema_keep_cmd;
extern const char D_003C0118[], D_003C0138[], D_003C0150[], D_003C0160[], D_003C0170[];

int sceCdSearchFile(sceCdlFILE *fp, const char *name)
{
    int i;
    int j;
    int ret;

    cmd_sem_init();
    if (_sceCd_ncmd_semid != PollSema(_sceCd_ncmd_semid)) {
        return 0;
    }
    ncmd_sema_keep_cmd = 1;
    ReferThreadStatus(D_003F6990, &D_003F6998);
    if (sceCdSync(1)) {
        SignalSema(_sceCd_ncmd_semid);
        return 0;
    }
    sceSifInitRpc(0);
    if (_sf_bind < 0) {
        while (1) {
            if (sceSifBindRpc(&D_003F6B80, 0x80000597, 0) < 0) {
                if (SCE_CD_debug > 0) {
                    scePrintf(D_003C0118);
                }
                i = 0x100000;
                while (i--)
                    ;
                continue;
            }
            if (D_003F6B80.serve != 0) {
                _sf_bind = 0;
                break;
            }
            i = 0x100000;
            while (i--)
                ;
        }
    }
    for (j = 0; j < 256 && (D_003F6A00.name[j] = name[j]) != 0; j++)
        ;
    if (j == 256) {
        D_003F6A00.name[255] = 0;
    }
    D_003F6A00.addr = &D_003F6A00;
    if (SCE_CD_debug > 0) {
        scePrintf(D_003C0138, D_003F6A00.name);
    }
    sceSifWriteBackDCache(&D_003F6A00, 0x128);
    if (sceSifCallRpc(&D_003F6B80, 0, 0, &D_003F6A00, 0x128, D_003F6B40, 4, 0, 0) < 0) {
        SignalSema(_sceCd_ncmd_semid);
        return 0;
    }
    memcpy((char *)fp, UNCACHED(&D_003F6A00), 0x24);
    if (SCE_CD_debug > 0) {
        scePrintf(D_003C0150, fp->name);
    }
    if (SCE_CD_debug > 0) {
        scePrintf(D_003C0160, fp->size);
    }
    if (SCE_CD_debug > 0) {
        scePrintf(D_003C0170, fp->lsn);
    }
    ret = *(int *)UNCACHED(D_003F6B40);
    SignalSema(_sceCd_ncmd_semid);
    return ret;
}
