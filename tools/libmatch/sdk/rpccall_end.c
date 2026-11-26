/* sceusbkbinit/rpccall_end */
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK iSignalSema(s32);                           /* extern */
extern s32 D_005526E0;

void rpccall_end(void) {
    iSignalSema(D_005526E0);
}
