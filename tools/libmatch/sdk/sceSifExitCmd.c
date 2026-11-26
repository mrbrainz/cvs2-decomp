typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK DisableDmac(M2C_UNK);                       /* extern */
M2C_UNK RemoveDmacHandler(M2C_UNK, s32);            /* extern */
extern s32 D_003F3754;
extern s32 _cmd_init_check;

void sceSifExitCmd(void) {
    DisableDmac(5);
    RemoveDmacHandler(5, D_003F3754);
    _cmd_init_check = 0;
}
