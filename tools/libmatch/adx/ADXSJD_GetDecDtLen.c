typedef int s32;

typedef struct {
    char pad_0[0x30];
    s32 f_30;
} ARG0_T;
s32 ADXSJD_GetDecDtLen(ARG0_T *arg0) {
    return arg0->f_30;
}
