typedef int s32;

typedef struct {
    char pad_0[0x14];
    s32 f_14;
} ARG0_T;
void ADXSTM_SetRdSct(ARG0_T *arg0, s32 arg1) {
    arg0->f_14 = (s32) (arg1 << 0xB);
}
