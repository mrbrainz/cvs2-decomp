typedef int s32;

typedef struct {
    char pad_0[0x34];
    s32 f_34;
} ARG0_T;
void ADXSJD_SetDecPos(ARG0_T *arg0, s32 arg1) {
    arg0->f_34 = arg1;
}
