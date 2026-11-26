typedef int s32;

typedef struct {
    char pad_0[0x4C];
    s32 f_4c;
} ARG0_T;
s32 ADXT_GetLpCnt(ARG0_T *arg0) {
    return arg0->f_4c;
}
