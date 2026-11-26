typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK ADXERR_CallErrFunc2(M2C_UNK *, s32);        /* extern */
s32 ADXSTMF_CreateCvfs(s32, M2C_UNK, s32, M2C_UNK); /* extern */
M2C_UNK ADXSTM_Seek(s32, M2C_UNK);                  /* extern */
s32 cvFsGetFileSize();                              /* extern */
s32 cvFsGetFileSizeEx(s32, s32);                    /* extern */
s32 cvFsOpen(s32, s32, M2C_UNK);                    /* extern */
extern char D_003D8458[];

s32 ADXSTM_OpenFnameEx(s32 arg0, s32 arg1, M2C_UNK arg2) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_v0;

    if (arg1 == 0) {
        var_v0 = cvFsGetFileSize();
    } else {
        var_v0 = cvFsGetFileSizeEx(arg0, arg1);
    }
    temp_v0_2 = cvFsOpen(arg0, arg1, 0);
    if (temp_v0_2 == 0) {
        ADXERR_CallErrFunc2(D_003D8458, arg0);
        return 0;
    }
    temp_v0 = ADXSTMF_CreateCvfs(temp_v0_2, 0, var_v0, arg2);
    if (temp_v0 != 0) {
        ADXSTM_Seek(temp_v0, 0);
    }
    return temp_v0;
}
