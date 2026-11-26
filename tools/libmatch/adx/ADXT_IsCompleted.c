typedef signed char s8;
typedef int s32;

typedef struct {
    char pad_0[0x1];
    s8 f_1;
} ARG0_T;
s32 ADXT_IsCompleted(ARG0_T *arg0) {
    return arg0->f_1 == 5;
}
