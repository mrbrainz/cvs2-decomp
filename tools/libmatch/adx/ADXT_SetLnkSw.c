typedef signed char s8;

typedef struct {
    char pad_0[0x98];
    s8 f_98;
} ARG0_T;
void ADXT_SetLnkSw(ARG0_T *arg0, s8 arg1) {
    arg0->f_98 = arg1;
}
