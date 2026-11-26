typedef int s32;

typedef struct {
    char pad_0[0x44];
    s32 f_44;
} ARG0_T;
void ADXSJD_SetTrapDtLen(ARG0_T *arg0, s32 arg1) {
    arg0->f_44 = arg1;
}
