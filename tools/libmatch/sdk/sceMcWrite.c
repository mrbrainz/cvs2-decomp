/* scemcinit/sceMcWrite ee-gcc2.9-991111 -O2 -G0 */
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

int sceMcWrite(int fd, const void *buff, int size) {
    unsigned int i;
    int n;
    unsigned int base;
    const unsigned char *p = buff;
    int ret;

    if (PollSema(semaidRegFunc) < 0) return -200;
    if (D_003F7000.serve == 0) {
        SignalSema(semaidRegFunc);
        return -100;
    }
    D_003F7080.fd = fd;
    if (size <= 16) {
        D_003F7080.mode = size;
        D_003F7080.unkC = 0;
        D_003F7080.buff = 0;
    } else {
        base = (unsigned int)buff - 16;
        n = (((unsigned int)buff - 1) & ~15) - base;
        D_003F7080.mode = n;
        D_003F7080.unkC = size - n;
        D_003F7080.buff = (char *)buff + n;
    }
    for (i = 0; i < D_003F7080.mode; i++) D_003F7080.data[i] = p[i];
    FlushCache(0);
    ret = sceSifCallRpc(&D_003F7000, 6, 1, &D_003F7080, sizeof(D_003F7080), D_003F85C0, 4, 0, 0);
    if (ret == 0) mcRunCmdNo = 6;
    else SignalSema(semaidRegFunc);
    return ret;
}
