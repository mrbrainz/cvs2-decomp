typedef int s32;

typedef struct {
    char pad_0[0x20];
    s32 f_20;
} ARG0_T;
void ADXAMP_SetSfreq(ARG0_T *arg0, s32 arg1) {
    arg0->f_20 = arg1;
}
