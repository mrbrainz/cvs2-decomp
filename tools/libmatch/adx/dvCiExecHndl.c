/* dvci_2F9568/dvCiExecHndl — ee-gcc2.9-991111 -O2 -G0 */
typedef signed char s8;
typedef int s32;
typedef s32 M2C_UNK;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))

M2C_UNK InvalidDCache(s32, s32);                    /* extern */
s32 SRD_GetStat();                                  /* extern */

s32 dvCiExecHndl(void *arg0) {
    s32 temp_a0;
    s32 temp_v0;

    if (M2C_FIELD(arg0, s8 *, 2) == 2) {
        temp_v0 = SRD_GetStat();
        if (temp_v0 == 9) {
            M2C_FIELD(arg0, s8 *, 2) = 3;
        }
        if (temp_v0 == 3) {
            temp_a0 = M2C_FIELD(arg0, s32 *, 0x14);
            InvalidDCache(temp_a0, (temp_a0 + (M2C_FIELD(arg0, s32 *, 0x10) << 0xB)) - 1);
            M2C_FIELD(arg0, s8 *, 2) = 1;
            return M2C_FIELD(arg0, s32 *, 0xC) = (s32) (M2C_FIELD(arg0, s32 *, 0xC) + M2C_FIELD(arg0, s32 *, 0x10));
        }
    }
}
