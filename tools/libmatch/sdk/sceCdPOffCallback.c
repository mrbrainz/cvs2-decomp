typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK DIntr();                                    /* extern */
M2C_UNK EIntr();                                    /* extern */
M2C_UNK PowerOffCB();                               /* extern */
extern s32 D_003F6984;
extern s32 D_003F6988;
extern s32 _icmd_bind;

s32 sceCdPOffCallback(s32 arg0, s32 arg1) {
    s32 temp_s0;

    if (_icmd_bind < 0) {
        PowerOffCB();
    }
    DIntr();
    temp_s0 = D_003F6984;
    D_003F6988 = arg1;
    D_003F6984 = arg0;
    EIntr();
    return temp_s0;
}
