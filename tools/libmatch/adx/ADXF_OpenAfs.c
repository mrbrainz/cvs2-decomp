/* adxf_2EE5E8/ADXF_OpenAfs */
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK ADXCRS_Lock();                              /* extern */
M2C_UNK ADXCRS_Unlock();                            /* extern */
M2C_UNK ADXF_Close(s32);                            /* extern */
s32 adxf_CreateAdxFs();                             /* extern */
s32 adxf_SetAfsFileInfo(s32, s32, s32);             /* extern */
M2C_UNK adxf_SetCmdHstry(M2C_UNK, M2C_UNK, s32, s32, M2C_UNK); /* extern */

s32 ADXF_OpenAfs(s32 arg0, s32 arg1) {
    s32 var_s0;

    adxf_SetCmdHstry(2, 0, arg0, arg1, -1);
    ADXCRS_Lock();
    var_s0 = adxf_CreateAdxFs();
    if ((var_s0 != 0) && (adxf_SetAfsFileInfo(var_s0, arg0, arg1) < 0)) {
        ADXF_Close(var_s0);
        var_s0 = 0;
    }
    ADXCRS_Unlock();
    adxf_SetCmdHstry(2, 1, arg0, arg1, -1);
    return var_s0;
}
