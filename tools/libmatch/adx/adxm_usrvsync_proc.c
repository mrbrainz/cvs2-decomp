/* adxm/adxm_usrvsync_proc — ee-gcc2.9-991111 -O2 */
volatile long adxm_usrvsync_loop;
volatile long adxm_usrvsync_cnt;
volatile long adxm_usrvsync_exit;
volatile int adxm_id_usridle;

void adxm_SuspendThread(int id);
void SVM_ExecSvrUsrVsync(void);
void adxm_SleepThread(void);
void ExitDeleteThread(void);

void adxm_usrvsync_proc(void) {
    while (adxm_usrvsync_loop == 0) {
        adxm_usrvsync_cnt++;
        if (adxm_id_usridle != 0) {
            adxm_SuspendThread(adxm_id_usridle);
        }
        SVM_ExecSvrUsrVsync();
        adxm_SleepThread();
    }
    adxm_usrvsync_exit = 1;
    ExitDeleteThread();
}
