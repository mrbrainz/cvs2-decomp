typedef int s32;

typedef struct {
    char pad_0[0x2C];
    s32 f_2c;
} ARG0_T;
s32 ADXSTM_SetReqRdSize(ARG0_T *arg0, s32 arg1) {
    arg0->f_2c = arg1;
    return 1;
}
