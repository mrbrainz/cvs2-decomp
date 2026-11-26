typedef signed char s8;
typedef short s16;
typedef int s32;
typedef s32 M2C_UNK;

typedef struct {
    char pad_0[0x2];
    s8 f_2;
    char pad_1[0x5];
    s32 f_8;
    char pad_2[0x4];
    s32 f_10;
    char pad_3[0x28];
    s16 f_3c;
    s16 f_3e;
} ARG0_T;
M2C_UNK ADXSTM_SetBufSize(s32, s32, s32);           /* extern */
M2C_UNK ADXSTM_SetEos(s32, M2C_UNK);                /* extern */
M2C_UNK ADXSTM_Start(s32);                          /* extern */
M2C_UNK adxt_start_sj(void *, s32);                 /* extern */

void adxt_start_stm(ARG0_T *arg0) {
    ADXSTM_SetBufSize(arg0->f_8, arg0->f_3e << 0xB, arg0->f_3c << 0xB);
    ADXSTM_SetEos(arg0->f_8, 0x19);
    ADXSTM_Start(arg0->f_8);
    adxt_start_sj(arg0, arg0->f_10);
    arg0->f_2 = 0;
}
