/* sceusbkbinit/sceUsbKbSetLEDMode ee-gcc2.9-991111 -O2 -G0 */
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
extern char D_005526E8[];
extern char D_003DA5C0[];
int sceUsbKbSetLEDMode(int no, unsigned int mode) {
    int ret;
    if (no >= D_00552640.max) {
        return -11;
    }
    if (mode >= 3) {
        return -12;
    }
    D_00552640.kb[no].led_mode = mode;
    D_00552740[0] = no;
    D_00552740[1] = mode;
    WaitSema(D_00552640.sema);
    ret = sceSifCallRpc(D_005526E8, 5, 1, D_00552740, 0x10, D_00552780, 0x10, rpccall_end, 0);
    if (ret != 0) {
        printf(D_003DA5C0, ret);
        return -2;
    }
    D_00552640.func = 5;
    D_00552640.no = no;
    D_00552640.data = 0;
    return 0;
}
