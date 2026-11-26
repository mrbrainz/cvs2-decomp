/* adxm/ADXPS2_ExecServerEx — ee-gcc2.9-991111 -O2 */
extern void ADXT_ExecServer(void);
extern void ADXT_ExecFsSvr(void);
volatile int adxps2_exec_svr;

int ADXPS2_ExecServerEx(void) {
    if (adxps2_exec_svr == 0) {
        adxps2_exec_svr = 1;
        ADXT_ExecServer();
        ADXT_ExecFsSvr();
        adxps2_exec_svr = 0;
    }
    return 0;
}
