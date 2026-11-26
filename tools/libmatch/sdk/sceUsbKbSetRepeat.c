typedef struct {
    int pad0[5];
    int f14;
    int f18;
    int f1C;
    int pad1[6];
} UsbKbEntry;

extern UsbKbEntry *D_00552644;

int sceUsbKbSetRepeat(int no, int sta, int intv) {
    int ret = -11;
    if (sta < 0) {
        return ret;
    }
    if (intv < 0) {
        return -12;
    }
    D_00552644[no].f1C = intv;
    D_00552644[no].f18 = sta;
    D_00552644[no].f14 = 0;
    return 0;
}
