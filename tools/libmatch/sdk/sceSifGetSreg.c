/* scesifsendcmd/sceSifGetSreg */
typedef int s32;

extern s32 D_003F3880[];

s32 sceSifGetSreg(s32 arg0) {
    return D_003F3880[arg0];
}
