/* scemcinit/sceMcDelete ee-gcc2.9-991111 -O2 -G0 */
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

char *strncpy(char *, const char *, unsigned int);

int sceMcDelete(int port, int slot, const char *name) {
    int ret;

    if (PollSema(semaidRegFunc) < 0) {
        return -200;
    }
    if (D_003F7000.serve == 0) {
        SignalSema(semaidRegFunc);
        return -100;
    }
    if (name == 0 || *name == 0) {
        SignalSema(semaidRegFunc);
        return -210;
    }
    strncpy(D_003F70B0.name, name, 1023);
    D_003F70B0.port = port;
    D_003F70B0.slot = slot;
    D_003F70B0.name[1023] = 0;
    D_003F70B0.flag = 0;
    ret = sceSifCallRpc(&D_003F7000, 15, 1, &D_003F70B0, sizeof(D_003F70B0), &D_003F85C0, 4, 0, 0);
    if (ret == 0) {
        mcRunCmdNo = 15;
    } else {
        SignalSema(semaidRegFunc);
    }
    return ret;
}
