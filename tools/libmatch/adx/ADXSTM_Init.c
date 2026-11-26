typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK memset(M2C_UNK *, M2C_UNK, M2C_UNK);        /* extern */
extern M2C_UNK adxstmf_obj;

s32 ADXSTM_Init(void) {
    memset(&adxstmf_obj, 0, 0xA00);
    return 1;
}
