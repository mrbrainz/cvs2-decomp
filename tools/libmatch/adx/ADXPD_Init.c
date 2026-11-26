/* adxpd/ADXPD_Init */
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK memset(M2C_UNK *, M2C_UNK, M2C_UNK);        /* extern */
extern M2C_UNK adxpd_obj;

void ADXPD_Init(void) {
    memset(&adxpd_obj, 0, 0x1A0);
}
