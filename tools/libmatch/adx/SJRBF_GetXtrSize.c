typedef int s32;

typedef struct {
    char pad_0[0x24];
    s32 f_24;
} ARG0_T;
s32 SJRBF_GetXtrSize(ARG0_T *arg0) {
    return arg0->f_24;
}
