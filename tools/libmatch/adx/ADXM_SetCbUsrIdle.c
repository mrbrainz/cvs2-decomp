/* adxm/ADXM_SetCbUsrIdle */
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK SVM_SetCbSvrId(M2C_UNK, M2C_UNK, s32, s32); /* extern */

void ADXM_SetCbUsrIdle(s32 arg0, s32 arg1) {
    SVM_SetCbSvrId(6, 0, arg0, arg1);
}
