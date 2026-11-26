typedef int s32;

typedef struct {
    char pad_0[0x20];
    s32 f_20;
} ARG0_T;
s32 SJRBF_GetBufSize(ARG0_T *arg0) {
    return arg0->f_20;
}
