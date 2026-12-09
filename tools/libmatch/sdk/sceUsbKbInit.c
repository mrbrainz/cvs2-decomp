/* sceusbkbinit/sceUsbKbInit ee-gcc2.9-991111 -O2 -G0 */
typedef struct {
    int led_mode;
    int f4;
    int arrange;
    int read_mode;
    int f10;
    int f14;
    int f18;
    int f1C;
    unsigned short f20;
    unsigned short f22;
    int pad24[2];
    int f2C;
    int f30;
    int f34;
} KbEntry;
typedef struct {
    int max;
    KbEntry *kb;
    int pad8[2];
    int f10;
    int pad14[31];
    int func;
    int no;
    void *data;
    int intc;
    int sema;
} KbCtl;
extern KbCtl D_00552640;
extern unsigned char D_00552740[];
extern char D_00552780[];
void rpccall_end(void *);
int sceSifCallRpc(void *, unsigned int, unsigned int, void *, int, void *, int, void (*)(void *), void *);
int WaitSema(int);
int DeleteSema(int);
int printf(const char *, ...);
typedef struct { int pad[9]; void *serve; } SifClient;
typedef struct { int count; int max; int init; int wait; int attr; int option; } SemaParam;
typedef struct { int max; int now; unsigned char status[0x88]; } KbInfo;
extern SifClient D_005526E8;
extern char D_003DA480[], D_003DA498[];
void sceSifInitRpc(unsigned int);
int sceSifBindRpc(SifClient *, unsigned int, unsigned int);
int CreateSema(SemaParam *);
int sceUsbKbGetInfo(KbInfo *);
int sceUsbKbSync(int, int *);
void *malloc(unsigned int);
int DisableIntc(int);
int EnableIntc(int);
int AddIntcHandler(int, int (*)(int), int);
int vblank_e_handler(int);
int sceUsbKbInit(int *max) {
    KbInfo info;
    SemaParam sp;
    int result;
    unsigned int i;

    sceSifInitRpc(0);
    while (1) {
        if (sceSifBindRpc(&D_005526E8, 0x80000211, 0) < 0) {
            printf(D_003DA480);
            return -1;
        }
        if (D_005526E8.serve != 0) {
            break;
        }
        i = 0x10000;
        while (i--) {
        }
    }
    sp.init = 1;
    sp.max = 1;
    D_00552640.sema = CreateSema(&sp);
    if (D_00552640.sema == -1) {
        printf(D_003DA498);
        return -1;
    }
    if (sceUsbKbGetInfo(&info) != 0) {
        return -1;
    }
    sceUsbKbSync(0, &result);
    if (result != 0) {
        return -1;
    }
    if (info.max <= 0) {
        return -1;
    }
    D_00552640.max = info.max;
    *max = info.max;
    D_00552640.kb = malloc(info.max * sizeof(KbEntry));
    if (D_00552640.kb == 0) {
        return -1;
    }
    for (i = 0; i < info.max; i++) {
        D_00552640.kb[i].led_mode = 1;
        D_00552640.kb[i].f4 = 1;
        D_00552640.kb[i].arrange = 1;
        D_00552640.kb[i].read_mode = 0;
        D_00552640.kb[i].f10 = 0;
        D_00552640.kb[i].f14 = 0;
        D_00552640.kb[i].f18 = 0;
        D_00552640.kb[i].f1C = 0;
        D_00552640.kb[i].f20 = 0;
        D_00552640.kb[i].f2C = 0;
        D_00552640.kb[i].f30 = 0;
        D_00552640.kb[i].f34 = 0;
    }
    D_00552640.f10 = 0;
    DisableIntc(3);
    D_00552640.intc = AddIntcHandler(3, vblank_e_handler, -1);
    if (D_00552640.intc < 0) {
        return -1;
    }
    EnableIntc(3);
    return 0;
}
