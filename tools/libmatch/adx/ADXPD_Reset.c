typedef int s32;

typedef struct {
    char pad_0[0xC];
    s32 f_c;
} ARG0_T;
void ADXPD_Reset(ARG0_T *arg0) {
    if (arg0->f_c == 3) {
        arg0->f_c = 0;
    }
}
