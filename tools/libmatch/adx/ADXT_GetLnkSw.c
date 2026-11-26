typedef signed char s8;

typedef struct {
    char pad_0[0x98];
    s8 f_98;
} ARG0_T;
s8 ADXT_GetLnkSw(ARG0_T *arg0) {
    return arg0->f_98;
}
