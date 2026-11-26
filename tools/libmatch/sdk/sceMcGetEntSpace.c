/* scemcinit/sceMcGetEntSpace — ee-gcc2.9-991111 -O2 -G0 */
int sceSifCallRpc(void *, unsigned int, unsigned int, void *, int, void *, int, void (*)(void *), void *);
typedef struct { int pad[9]; int serve; } McCd;
extern McCd D_003F7000;
extern char D_003F85C0[];
extern int mcRunCmdNo;
extern int semaidRegFunc;
int PollSema(int);
int SignalSema(int);
void sceSifWriteBackDCache(void *, int);
char *strncpy(char *, const char *, unsigned int);
typedef struct { int port; int slot; int flags; int maxent; void *table; char name[0x400]; } McNameCmd;
extern McNameCmd D_003F70B0;
int sceMcGetEntSpace(int port, int slot, const char *path) {
    int ret;
    if (PollSema(semaidRegFunc) < 0) return -200;
    if (D_003F7000.serve == 0) { SignalSema(semaidRegFunc); return -100; }
    if (path == 0 || *path == 0) { SignalSema(semaidRegFunc); return -210; }
    D_003F70B0.port = port;
    D_003F70B0.slot = slot;
    strncpy(D_003F70B0.name, path, 0x3FF);
    D_003F70B0.name[0x3FF] = 0;
    ret = sceSifCallRpc(&D_003F7000, 0x12, 1, &D_003F70B0, 0x414, D_003F85C0, 4, 0, 0);
    if (ret == 0) mcRunCmdNo = 0x12;
    else SignalSema(semaidRegFunc);
    return ret;
}
