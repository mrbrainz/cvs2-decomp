typedef signed char s8;

typedef struct {
    char pad_0[0x70];
    s8 f_70;
} ARG0_T;
void ADXT_SetWaitPlayStart(ARG0_T *arg0, s8 arg1) {
    arg0->f_70 = arg1;
}
