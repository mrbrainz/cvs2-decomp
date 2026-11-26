/* adxt_2F0540/ADXT_VsyncProc — ee-gcc2.9-991111 -O2 */
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK ADXT_ExecServer();                          /* extern */
s32 adxt_vsync_cnt;

void ADXT_VsyncProc(void) {
    adxt_vsync_cnt += 1;
    ADXT_ExecServer();
}
