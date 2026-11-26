/* adxstm/ADXSTM_ExecServer */
typedef signed char s8;
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK ADXCRS_Lock();                              /* extern */
M2C_UNK ADXCRS_Unlock();                            /* extern */
M2C_UNK ADXSTMF_ExecHndl(s8 *);                     /* extern */
extern s8 adxstmf_obj;

void ADXSTM_ExecServer(void) {
    s32 var_s1;
    s8 *var_s0;

    var_s1 = 0x27;
    ADXCRS_Lock();
    var_s0 = &adxstmf_obj;
    do {
        if (*var_s0 == 1) {
            ADXSTMF_ExecHndl(var_s0);
        }
        var_s1 -= 1;
        var_s0 += 0x40;
    } while (var_s1 >= 0);
    ADXCRS_Unlock();
}
