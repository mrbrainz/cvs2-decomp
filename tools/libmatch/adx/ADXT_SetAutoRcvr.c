typedef signed char s8;

typedef struct {
    char pad_0[0x6D];
    s8 f_6d;
} ARG0_T;
void ADXT_SetAutoRcvr(ARG0_T *arg0, s8 arg1) {
    arg0->f_6d = arg1;
}
