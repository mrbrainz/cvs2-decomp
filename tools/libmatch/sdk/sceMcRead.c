/* scemcinit/sceMcRead — ee-gcc2.9-991111 -O2 -G0 */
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
typedef struct { int fd; int pad4; int pad8; int size; int pad10; int pad14; void *buff; void *origPtr; } McDesc;
extern McDesc D_003F7080;
extern char D_003F7500[];
void mceIntrReadFixAlign(void *);
int sceMcRead(int fd, void *buff, int size) {
    int ret;
    if (PollSema(semaidRegFunc) < 0) return -200;
    if (D_003F7000.serve == 0) { SignalSema(semaidRegFunc); return -100; }
    D_003F7080.fd = fd;
    D_003F7080.origPtr = D_003F7500;
    D_003F7080.buff = buff;
    D_003F7080.size = size;
    sceSifWriteBackDCache(buff, size);
    sceSifWriteBackDCache(D_003F7500, 0xC0);
    ret = sceSifCallRpc(&D_003F7000, 5, 1, &D_003F7080, 0x30, D_003F85C0, 4, mceIntrReadFixAlign, D_003F7500);
    if (ret == 0) mcRunCmdNo = 5;
    else SignalSema(semaidRegFunc);
    return ret;
}
