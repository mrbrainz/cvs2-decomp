typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK memset(M2C_UNK *, M2C_UNK, M2C_UNK);        /* extern */
extern char D_003F6468[];
extern s32 _fs_init;

s32 sceFsReset(void) {
    _fs_init = 0;
    memset(D_003F6468, 0, 4);
    return 0;
}
