/* adxt_2F0540/ADXT_ConfigVsyncSvr — ee-gcc2.9-991111 -O2 */
typedef int s32;

extern s32 adxt_vsync_svr_flag;

void ADXT_ConfigVsyncSvr(s32 arg0) {
    adxt_vsync_svr_flag = arg0;
}
