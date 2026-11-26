/* adxm/ADXPS2_ExecServer */
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK ADXT_ExecFsSvr();                           /* extern */
M2C_UNK ADXT_ExecServer();                          /* extern */

void ADXPS2_ExecServer(void) {
    ADXT_ExecServer();
    ADXT_ExecFsSvr();
}
