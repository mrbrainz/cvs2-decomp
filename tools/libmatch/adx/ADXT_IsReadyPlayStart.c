typedef signed char s8;

typedef struct {
    char pad_0[0x71];
    s8 f_71;
} ARG0_T;
s8 ADXT_IsReadyPlayStart(ARG0_T *arg0) {
    return arg0->f_71;
}
