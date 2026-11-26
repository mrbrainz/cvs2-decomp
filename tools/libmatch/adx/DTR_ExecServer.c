/* dtr/DTR_ExecServer */
typedef signed char s8;
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK DTR_ExecHndl(s8 *);                         /* extern */
M2C_UNK DTX_ExecServer();                           /* extern */
extern s8 dtr_obj;

void DTR_ExecServer(void) {
    s32 var_s1;
    s8 *var_s0;

    var_s1 = 0xF;
    var_s0 = &dtr_obj;
    do {
        if (*var_s0 == 1) {
            DTR_ExecHndl(var_s0);
        }
        var_s1 -= 1;
        var_s0 += 0x40;
    } while (var_s1 >= 0);
    DTX_ExecServer();
}
