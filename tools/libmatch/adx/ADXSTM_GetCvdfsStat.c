typedef int s32;

typedef struct {
    char pad_0[0x8];
    s32 f_8;
} ARG0_T;
s32 cvFsGetStat(s32);                               /* extern */

void ADXSTM_GetCvdfsStat(ARG0_T *arg0, s32 *arg1) {
    *arg1 = cvFsGetStat(arg0->f_8);
}
