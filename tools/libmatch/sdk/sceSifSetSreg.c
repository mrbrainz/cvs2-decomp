/* scesifsendcmd/sceSifSetSreg */
typedef int s32;

extern s32 D_003F3880[];

s32 sceSifSetSreg(s32 arg0, s32 arg1) {
    D_003F3880[arg0] = arg1;
    return arg1;
}
