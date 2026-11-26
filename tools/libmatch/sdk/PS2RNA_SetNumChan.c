typedef signed char s8;

typedef struct {
    char pad_0[0x26];
    s8 f_26;
} ARG0_T;
void PS2RNA_SetNumChan(ARG0_T *arg0, s8 arg1) {
    arg0->f_26 = arg1;
}
