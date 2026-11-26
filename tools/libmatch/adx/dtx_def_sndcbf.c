/* dtx/dtx_def_sndcbf — ee-gcc2.9-991111 -O2 */
typedef signed char s8;
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK sprintf(s32, M2C_UNK *, s32, s32);          /* extern */
extern char D_003D9400[];
extern s32 cnt_19;

void dtx_def_sndcbf(s32 unused_arg0, s32 arg1, s32 arg2) {
    s32 var_a3;
    s8 *temp_a0;

    var_a3 = 0;
    if (arg2 > 0) {
        do {
            temp_a0 = arg1 + var_a3;
            var_a3 += 1;
            *temp_a0 = -0x56;
        } while (var_a3 < arg2);
    }
    sprintf(arg1, D_003D9400, cnt_19, var_a3);
    cnt_19 += 1;
}
