typedef signed char s8;
typedef int s32;

typedef struct {
    char pad_0[0x1];
    s8 f_1;
    char pad_1[0x3A];
    s32 f_3c;
} ARG0_T;
void DTR_Start(ARG0_T *arg0) {
    arg0->f_3c = 0;
    arg0->f_1 = 1;
}
