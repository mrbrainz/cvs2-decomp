/* adxm/adxm_mwidle_proc ee-gcc2.9-991111 -O2 */
volatile long adxm_mwidle_loop;
volatile long adxm_mwidle_cnt;
volatile long adxm_mwidle_exit;
volatile int adxm_goto_border_flag;
volatile int adxm_id_usridle;

int SVM_ExecSvrMwIdle(void);
int adxm_ResumeThread(int id);
void adxm_WakeupThread(int id);
void adxm_SleepThread(void);
void ExitDeleteThread(void);

void adxm_mwidle_proc(void) {
    int ret;

    while (adxm_mwidle_loop == 0) {
        adxm_mwidle_cnt++;
        ret = SVM_ExecSvrMwIdle();
        if (adxm_goto_border_flag == 1) {
            adxm_goto_border_flag = 0;
            adxm_SleepThread();
        }
        if (ret == 0) {
            if (adxm_ResumeThread(adxm_id_usridle) == adxm_id_usridle) {
                adxm_WakeupThread(adxm_id_usridle);
            }
            adxm_SleepThread();
        }
    }
    adxm_mwidle_exit = 1;
    ExitDeleteThread();
}
