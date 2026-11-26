typedef short s16;

typedef struct {
    char pad_0[0x3E];
    s16 f_3e;
} ARG0_T;
void ADXT_SetReloadSct(ARG0_T *arg0, s16 arg1) {
    arg0->f_3e = arg1;
}
