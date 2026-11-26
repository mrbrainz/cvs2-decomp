/* sceusbkbinit/sceUsbKbGetInfo — ee-gcc2.9-991111 -O2 -G0 */
int sceSifCallRpc(void *, unsigned int, unsigned int, void *, int, void *, int, void (*)(void *), void *);
typedef struct { int pad[0x24]; int flag; int pad94; void *info; int pad9C; int sema; } KbCtl;
extern KbCtl D_00552640;
extern char D_005526E8[];
extern char D_00552740[];
extern char D_00552780[];
extern char D_003DA510[];
void rpccall_end(void *);
int WaitSema(int);
int printf(const char *, ...);
int sceUsbKbGetInfo(void *info) {
    int ret;
    WaitSema(D_00552640.sema);
    ret = sceSifCallRpc(D_005526E8, 1, 1, D_00552740, 0x10, D_00552780, 0x90, rpccall_end, 0);
    if (ret != 0) {
        printf(D_003DA510, ret);
        return -2;
    }
    D_00552640.info = info;
    D_00552640.flag = 1;
    return 0;
}
