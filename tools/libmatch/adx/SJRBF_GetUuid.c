typedef int s32;

typedef struct {
    char pad_0[0x8];
    s32 f_8;
} ARG0_T;
s32 SJRBF_GetUuid(ARG0_T *arg0) {
    return arg0->f_8;
}
