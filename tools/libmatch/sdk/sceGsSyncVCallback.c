/* scegssyncvcallback/sceGsSyncVCallback */
typedef int s32;
typedef s32 M2C_UNK;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))

s32 AddIntcHandler(M2C_UNK, s32, M2C_UNK);          /* extern */
M2C_UNK DisableIntc(M2C_UNK);                       /* extern */
M2C_UNK EnableIntc(M2C_UNK);                        /* extern */
M2C_UNK RemoveIntcHandler(M2C_UNK, s32);            /* extern */
void *sceGsGetGParam();                             /* extern */

s32 sceGsSyncVCallback(s32 arg0) {
    s32 temp_s2;
    void *temp_s0;

    temp_s0 = sceGsGetGParam();
    temp_s2 = M2C_FIELD(temp_s0, s32 *, 8);
    if (arg0 == 0) {
        DisableIntc(2);
        RemoveIntcHandler(2, M2C_FIELD(temp_s0, s32 *, 0xC));
        M2C_FIELD(temp_s0, s32 *, 0xC) = 0;
        M2C_FIELD(temp_s0, s32 *, 8) = 0;
    } else {
        if (temp_s2 != 0) {
            DisableIntc(2);
            RemoveIntcHandler(2, M2C_FIELD(temp_s0, s32 *, 0xC));
        }
        M2C_FIELD(temp_s0, s32 *, 8) = arg0;
        M2C_FIELD(temp_s0, s32 *, 0xC) = AddIntcHandler(2, arg0, -1);
        EnableIntc(2);
    }
    return temp_s2;
}
