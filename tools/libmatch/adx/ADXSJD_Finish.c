/* adxsjd/ADXSJD_Finish */
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK memset(M2C_UNK *, M2C_UNK, M2C_UNK);        /* extern */
extern M2C_UNK adxsjd_obj;

void ADXSJD_Finish(void) {
    memset(&adxsjd_obj, 0, 0x4E0);
}
