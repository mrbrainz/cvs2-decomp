typedef int s32;

typedef struct {
    char pad_0[0x38];
    s32 f_38;
} ARG0_T;
void ADXT_SetSvrFreq(ARG0_T *arg0, s32 arg1) {
    arg0->f_38 = arg1;
}
