/* adxt_2F36B0/ADXT_GetDecNumSmpl — ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;
typedef s32 M2C_UNK;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))

M2C_UNK ADXSJD_GetDecNumSmpl(s32);                  /* extern */

s32 ADXT_GetDecNumSmpl(void *arg0) {
    return ADXSJD_GetDecNumSmpl(M2C_FIELD(arg0, s32 *, 4));
}
