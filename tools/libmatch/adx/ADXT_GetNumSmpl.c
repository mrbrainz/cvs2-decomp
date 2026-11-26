/* adxt_2F36B0/ADXT_GetNumSmpl */
typedef signed char s8;
typedef int s32;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))

s32 ADXSJD_GetTotalNumSmpl(s32);                    /* extern */

s32 ADXT_GetNumSmpl(void *arg0) {
    s32 var_v0;

    if (M2C_FIELD(arg0, s8 *, 1) >= 2) {
        var_v0 = ADXSJD_GetTotalNumSmpl(M2C_FIELD(arg0, s32 *, 4));
    } else {
        var_v0 = 0;
    }
    return var_v0;
}
