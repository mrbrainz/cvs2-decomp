/* adxm/adxm_ShutdownSafeThrd ee-gcc2.9-991111 -O2 */
volatile long adxm_safe_exit;
volatile long adxm_safe_loop;
volatile int adxm_id_safe;
int ChangeThreadPriority(int id, int prio);
int WakeupThread(int id);
int ResumeThread(int id);
void adxm_ShutdownSafeThrd(void) {
    while (adxm_safe_exit == 0) {
        adxm_safe_loop = 1;
        ChangeThreadPriority(adxm_id_safe, 1);
        WakeupThread(adxm_id_safe);
        ResumeThread(adxm_id_safe);
    }
    adxm_safe_exit = 0;
    adxm_safe_loop = 0;
    adxm_id_safe = 0;
}
