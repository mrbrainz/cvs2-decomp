/* adxstm/ADXSTM_Close */
typedef int s32;
typedef s32 M2C_UNK;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))
#define NULL 0

M2C_UNK ADXSTMF_Destroy(void *);                    /* extern */
M2C_UNK ADXSTM_Stop();                              /* extern */
M2C_UNK cvFsClose(s32);                             /* extern */

void ADXSTM_Close(void *arg0) {
    s32 temp_a0;

    if (arg0 != NULL) {
        ADXSTM_Stop();
        temp_a0 = M2C_FIELD(arg0, s32 *, 8);
        if (temp_a0 != 0) {
            cvFsClose(temp_a0);
        }
        ADXSTMF_Destroy(arg0);
    }
}
