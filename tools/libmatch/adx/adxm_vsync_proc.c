/* adxm/adxm_vsync_proc ee-gcc2.9-991111 -O2 */
volatile long adxm_vsync_loop;
volatile long adxm_vsync_cnt;
volatile long adxm_vsync_exit;
volatile int adxm_id_mwidle;
volatile int adxm_id_main;
volatile int adxm_vsyncproc_exec_flag;

int adxm_SuspendThread(int id);
void adxm_WakeupThread(int id);
void SVM_ExecSvrVsync(void);
void adxm_SleepThread(void);
void ExitDeleteThread(void);

void adxm_vsync_proc(void) {
    while (adxm_vsync_loop == 0) {
        adxm_vsync_cnt++;
        if (adxm_id_mwidle != 0) {
            adxm_SuspendThread(adxm_id_mwidle);
        }
        adxm_vsyncproc_exec_flag = 1;
        SVM_ExecSvrVsync();
        adxm_vsyncproc_exec_flag = 0;
        adxm_WakeupThread(adxm_id_main);
        adxm_SleepThread();
    }
    adxm_vsync_exit = 1;
    ExitDeleteThread();
}
