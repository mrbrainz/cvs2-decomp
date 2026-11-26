typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK DIntr();                                    /* extern */
M2C_UNK EIntr();                                    /* extern */
M2C_UNK sceSifAddCmdHandler(M2C_UNK, M2C_UNK *, M2C_UNK); /* extern */
extern s32 Init_seq;
extern s32 _icmd_bind;
extern M2C_UNK _sceCd_Poff_Intr;

s32 PowerOffCB(void) {
    Init_seq = 1;
    DIntr();
    sceSifAddCmdHandler(0x80000012, &_sceCd_Poff_Intr, 0);
    EIntr();
    Init_seq = 0;
    _icmd_bind = 1;
    return 1;
}
