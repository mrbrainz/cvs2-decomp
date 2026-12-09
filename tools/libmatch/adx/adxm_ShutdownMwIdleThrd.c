/* adxm/adxm_ShutdownMwIdleThrd ee-gcc2.9-991111 -O2 */
volatile long adxm_mwidle_exit;
volatile long adxm_mwidle_loop;
volatile int adxm_id_mwidle;
int ChangeThreadPriority(int id, int prio);
int WakeupThread(int id);
int ResumeThread(int id);
void adxm_ShutdownMwIdleThrd(void) {
    while (adxm_mwidle_exit == 0) {
        adxm_mwidle_loop = 1;
        ChangeThreadPriority(adxm_id_mwidle, 1);
        WakeupThread(adxm_id_mwidle);
        ResumeThread(adxm_id_mwidle);
    }
    adxm_mwidle_exit = 0;
    adxm_mwidle_loop = 0;
    adxm_id_mwidle = 0;
}
