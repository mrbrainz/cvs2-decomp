typedef int s32;

typedef struct {
    char pad_0[0x8];
    s32 f_8;
} ARG0_T;
void ADXPD_SetMode(ARG0_T *arg0, s32 arg1) {
    arg0->f_8 = arg1;
}
