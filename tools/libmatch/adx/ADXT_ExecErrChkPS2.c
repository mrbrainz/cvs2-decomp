typedef short s16;
typedef int s32;

typedef struct {
    char pad_0[0x8];
    s32 f_8;
    char pad_1[0x54];
    s16 f_60;
} ARG0_T;
s32 ADXSTM_GetStat(s32);                            /* extern */

void ADXT_ExecErrChkPS2(ARG0_T *arg0) {
    s32 temp_a0;

    temp_a0 = arg0->f_8;
    if ((temp_a0 != 0) && (ADXSTM_GetStat(temp_a0) == 4)) {
        arg0->f_60 = -1;
    }
}
