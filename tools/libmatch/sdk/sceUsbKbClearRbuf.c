/* sceusbkbsetreadmode/sceUsbKbClearRbuf ee-gcc2.9-991111 -O2 -G0 */
typedef struct {
    int pad0[4];
    int unk10;
    int unk14;
    int pad18[2];
    short unk20;
    int pad24[2];
    int unk2C;
    int unk30;
    int unk34;
} KbWork;
typedef struct { unsigned int max; KbWork *kb; int pad8[38]; int sema; } KbInfo;
extern KbInfo D_00552640;
extern int D_005526E8[];
extern unsigned char D_00552740[];
extern unsigned char D_00552780[];
extern char D_003DA538[];
void rpccall_end(void *);
int WaitSema(int);
int printf(const char *, ...);
int sceSifCallRpc(void *, unsigned int, unsigned int, void *, int, void *, int, void *, void *);

int sceUsbKbClearRbuf(unsigned int no) {
    int ret;
    KbWork *kb;

    if (no >= D_00552640.max) {
        return -11;
    }
    D_00552740[0] = no;
    WaitSema(D_00552640.sema);
    ret = sceSifCallRpc(D_005526E8, 6, 1, D_00552740, 16, D_00552780, 0, rpccall_end, 0);
    if (ret != 0) {
        printf(D_003DA538, ret);
        return -2;
    }
    kb = &D_00552640.kb[no];
    kb->unk10 = 0;
    kb->unk14 = 0;
    kb->unk20 = 0;
    kb->unk2C = 0;
    kb->unk30 = 0;
    kb->unk34 = 0;
    return 0;
}
