typedef int s32;
typedef s32 M2C_UNK;

typedef struct {
    char pad_0[0x8];
    s32 f_8;
    char pad_1[0x4];
    s32 f_10;
} ARG0_T;
M2C_UNK cvFsSeek(s32, s32, M2C_UNK);                /* extern */
s32 cvFsTell(s32);                                  /* extern */

s32 ADXSTM_Seek(ARG0_T *arg0, s32 arg1) {
    cvFsSeek(arg0->f_8, arg0->f_10 + arg1, 0);
    return cvFsTell(arg0->f_8) - arg0->f_10;
}
