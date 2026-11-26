typedef int s32;

typedef struct {
    char pad_0[0x40];
    s32 f_40;
} ARG0_T;
void ADXSJD_SetTrapCnt(ARG0_T *arg0, s32 arg1) {
    arg0->f_40 = arg1;
}
