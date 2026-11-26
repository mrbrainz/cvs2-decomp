typedef signed char s8;

typedef struct {
    char pad_0[0x6C];
    s8 f_6c;
} ARG0_T;
void ADXT_SetLpFlg(ARG0_T *arg0, s8 arg1) {
    arg0->f_6c = arg1;
}
