/* scemcinit/sceMcSync ee-gcc2.9-991111 -O2 -G0 */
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
    int pad18[6];
} McFdArg;

typedef struct {
    int port;
    int slot;
    int flag;
    int unkC;
    int unk10;
    char name[1024];
} McNameArg;

extern sceSifClientData D_003F7000;
extern McFdArg D_003F7080;
extern McNameArg D_003F70B0;
extern int D_003F85C0;
extern int mcRunCmdNo;
extern int semaidRegFunc;
int PollSema(int);
int SignalSema(int);
int sceSifCallRpc(sceSifClientData *, unsigned int, unsigned int, void *, int, void *, int, void (*)(void *), void *);

int sceSifCheckStatRpc(sceSifClientData *);
void mcDelayThread(int);

int sceMcSync(int mode, int *cmd, int *result) {
    int busy;

    if (mcRunCmdNo == 0) {
        return -1;
    }
    busy = sceSifCheckStatRpc(&D_003F7000);
    if (mode == 0 && busy != 0) {
        while (sceSifCheckStatRpc(&D_003F7000)) {
            mcDelayThread(60);
        }
        busy = 0;
    }
    busy = busy == 0;
    if (cmd != 0) {
        *cmd = mcRunCmdNo;
    }
    if (busy) {
        mcRunCmdNo = 0;
        if (result != 0) {
            *result = D_003F85C0;
        }
        SignalSema(semaidRegFunc);
    }
    return busy;
}
