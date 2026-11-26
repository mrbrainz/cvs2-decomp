typedef int s32;

typedef struct {
    char pad_0[0x1C];
    s32 f_1c;
} ARG0_T;
s32 SJRBF_GetBufPtr(ARG0_T *arg0) {
    return arg0->f_1c;
}
