typedef struct {
    int pad[40];
    int semid;
} UsbKbGlobal;

extern UsbKbGlobal D_00552640;
extern int D_005526E8[];

int WaitSema(int);
int SignalSema(int);
int SetResult(void);
int sceSifCheckStatRpc(void *);

int sceUsbKbSync(int mode, int *result) {
    switch (mode) {
    case 0:
        WaitSema(D_00552640.semid);
        *result = SetResult();
        SignalSema(D_00552640.semid);
        return 0;
    case 1:
        if (sceSifCheckStatRpc(D_005526E8) == 0) {
            *result = SetResult();
            return 0;
        }
        return 1;
    default:
        return -11;
    }
}
