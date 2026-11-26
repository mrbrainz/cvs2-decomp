/* adxb_2EBC28/ADXB_Init */
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK ADXPD_Init();                               /* extern */
M2C_UNK memset(M2C_UNK *, M2C_UNK, M2C_UNK);        /* extern */
extern M2C_UNK adxb_obj;

void ADXB_Init(void) {
    ADXPD_Init();
    memset(&adxb_obj, 0, 0x5C0);
}
