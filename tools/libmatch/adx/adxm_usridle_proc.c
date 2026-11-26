/* adxm/adxm_usridle_proc — ee-gcc2.9-991111 -O2 */
volatile long adxm_usridle_loop;
volatile long adxm_usridle_cnt;
volatile long adxm_usridle_exit;
volatile int adxm_goto_border_flag;

int SVM_ExecSvrUsrIdle(void);
void adxm_SleepThread(void);
void ExitDeleteThread(void);

void adxm_usridle_proc(void) {
    int ret;

    while (adxm_usridle_loop == 0) {
        adxm_usridle_cnt++;
        ret = SVM_ExecSvrUsrIdle();
        if (adxm_goto_border_flag == 1) {
            adxm_goto_border_flag = 0;
            adxm_SleepThread();
        }
        if (ret == 0) {
            adxm_SleepThread();
        }
    }
    adxm_usridle_exit = 1;
    ExitDeleteThread();
}
