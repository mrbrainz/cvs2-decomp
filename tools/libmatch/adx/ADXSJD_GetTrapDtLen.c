typedef int s32;

typedef struct {
    char pad_0[0x44];
    s32 f_44;
} ARG0_T;
s32 ADXSJD_GetTrapDtLen(ARG0_T *arg0) {
    return arg0->f_44;
}
