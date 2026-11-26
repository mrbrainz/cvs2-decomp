typedef signed char s8;
typedef int s32;
typedef s32 M2C_UNK;

s32 SRD_GetStat();                                  /* extern */
M2C_UNK htCiExecHndl(s8 *);                         /* extern */
extern s8 htg_ci_obj;

void htCiExecServer(void) {
    s32 temp_v0;
    s8 *var_s0;

    temp_v0 = SRD_GetStat();
    if ((temp_v0 == 0) || (temp_v0 == 3) || (temp_v0 == 9)) {
        var_s0 = &htg_ci_obj;
        do {
            if (*var_s0 == 1) {
                htCiExecHndl(var_s0);
            }
            var_s0 += 0x24;
        } while ((s32) var_s0 < (s32) (&htg_ci_obj + 0x1D4));
    }
}
