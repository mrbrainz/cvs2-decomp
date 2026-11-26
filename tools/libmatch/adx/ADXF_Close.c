/* adxf_2EE5E8/ADXF_Close */
typedef signed char s8;
typedef int s32;
typedef s32 M2C_UNK;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))
#define NULL 0

M2C_UNK ADXCRS_Lock();                              /* extern */
M2C_UNK ADXCRS_Unlock();                            /* extern */
M2C_UNK ADXF_Stop(void *);                          /* extern */
M2C_UNK ADXSTM_Close(s32);                          /* extern */
M2C_UNK adxf_SetCmdHstry(M2C_UNK, M2C_UNK, void *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK memset(void *, M2C_UNK, M2C_UNK);           /* extern */

void ADXF_Close(void *arg0) {
    s32 temp_a0;

    adxf_SetCmdHstry(3, 0, arg0, -1, -1);
    if (arg0 != NULL) {
        ADXCRS_Lock();
        if (M2C_FIELD(arg0, s8 *, 1) == 2) {
            ADXF_Stop(arg0);
        }
        temp_a0 = M2C_FIELD(arg0, s32 *, 4);
        if (temp_a0 != 0) {
            ADXSTM_Close(temp_a0);
        }
        memset(arg0, 0, 0x138);
        ADXCRS_Unlock();
        adxf_SetCmdHstry(3, 1, arg0, -1, -1);
    }
}
