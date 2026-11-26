typedef int s32;

typedef struct {
    char pad_0[0x3C];
    s32 f_3c;
} ARG0_T;
void ADXSJD_SetTrapNumSmpl(ARG0_T *arg0, s32 arg1) {
    arg0->f_3c = arg1;
}
