typedef int s32;

typedef struct {
    char pad_0[0x98];
    s32 f_98;
} ARG0_T;
s32 ADXSJD_GetHdrLen(ARG0_T *arg0) {
    return arg0->f_98;
}
