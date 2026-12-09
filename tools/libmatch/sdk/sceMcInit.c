/* scemcinit/sceMcInit ee-gcc2.9-991111 -O2 -G0 */
typedef struct {
    int pad0[9];
    void *serve;
    int pad28[6];
} sceSifClientData;

typedef struct {
    int fd;
    int port;
    int slot;
    int unkC;
    int offset;
    int mode;
    char *buff;
    void *origPtr;
    unsigned char data[16];
} McFdArg;

typedef struct {
    int port;
    int slot;
    int flag;
    int unkC;
    void *table;
    char name[1024];
} McNameArg;

typedef struct {
    int create[2];
    int modify[2];
    unsigned int size;
    unsigned short attr;
    unsigned short reserve1;
    unsigned int reserve2[2];
    char name[32];
} McTable;

extern sceSifClientData D_003F7000;
extern McTable D_003F7040;
extern McFdArg D_003F7080;
extern McNameArg D_003F70B0;
extern char D_003F7500[];
extern int D_003F85C0[];
extern int mcRunCmdNo;
extern int semaidRegFunc;
int PollSema(int);
int SignalSema(int);
int FlushCache(int);
void sceSifWriteBackDCache(void *, int);
char *strncpy(char *, const char *, unsigned int);
int sceSifCallRpc(sceSifClientData *, unsigned int, unsigned int, void *, int, void *, int, void (*)(void *), void *);

struct SemaParam {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
};
extern const char D_003C0460[];
extern const char D_003C0478[];
extern const char D_003C04A0[];
int CreateSema(struct SemaParam *);
int WaitSema(int);
int sceMcSync(int, int *, int *);
void sceSifInitRpc(unsigned int);
int sceSifBindRpc(sceSifClientData *, unsigned int, unsigned int);
int printf(const char *, ...);

int sceMcInit(void) {
    struct SemaParam sema;
    int ret;
    int i;

    if (semaidRegFunc < 0) {
        sema.initCount = 1;
        sema.maxCount = 1;
        sema.option = 0;
        semaidRegFunc = CreateSema(&sema);
    }
    sceMcSync(0, 0, 0);
    WaitSema(semaidRegFunc);
    sceSifInitRpc(0);
    while (1) {
        if (sceSifBindRpc(&D_003F7000, 0x80000400, 0) < 0) {
            printf(D_003C0460);
            while (1)
                ;
        }
        if (D_003F7000.serve != 0) break;
        i = 0x100000;
        while (--i)
            ;
    }
    ret = sceSifCallRpc(&D_003F7000, 0xFE, 0, &D_003F7080, sizeof(D_003F7080), D_003F85C0, 12, 0, 0);
    SignalSema(semaidRegFunc);
    if (ret < 0) {
        D_003F7000.serve = 0;
        return ret - 100;
    }
    if (D_003F85C0[1] < 0x20A) {
        printf(D_003C0478);
        D_003F7000.serve = 0;
        return -120;
    }
    if (D_003F85C0[2] < 0x20E) {
        printf(D_003C04A0);
        D_003F7000.serve = 0;
        return -121;
    }
    return D_003F85C0[0];
}
