typedef int s32;

typedef struct {
    char pad_0[0x88];
    s32 f_88;
} ARG0_T;
void ADXT_SetTimeOfst(ARG0_T *arg0, s32 arg1) {
    arg0->f_88 = arg1;
}
