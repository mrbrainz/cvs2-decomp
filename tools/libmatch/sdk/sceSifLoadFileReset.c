typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK memset(M2C_UNK *, M2C_UNK, M2C_UNK);        /* extern */
extern char D_003F68E8[];
extern s32 _bind_check;

s32 sceSifLoadFileReset(void) {
    _bind_check = -1;
    memset(D_003F68E8, 0, 4);
    return 0;
}
