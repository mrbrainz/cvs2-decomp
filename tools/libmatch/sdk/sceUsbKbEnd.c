/* sceusbkbinit/sceUsbKbEnd ee-gcc2.9-991111 -O2 -G0 */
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
extern char D_003DA4B8[], D_003DA4E8[];
int DisableIntc(int);
int EnableIntc(int);
int RemoveIntcHandler(int, int);
void free(void *);
int sceUsbKbEnd(void) {
    int err = 0;
    int ret;
    DisableIntc(3);
    ret = RemoveIntcHandler(3, D_00552640.intc);
    if (ret < 0) {
        printf(D_003DA4B8);
        err++;
    }
    if (ret > 0) {
        EnableIntc(3);
    }
    free(D_00552640.kb);
    if (DeleteSema(D_00552640.sema) < 0) {
        printf(D_003DA4E8);
        err++;
    }
    if (err) {
        return -1;
    }
    return 0;
}
