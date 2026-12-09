/* adxm/adxm_ShutdownUsrIdleThrd ee-gcc2.9-991111 -O2 */
volatile long adxm_usridle_exit;
volatile long adxm_usridle_loop;
volatile int adxm_id_usridle;
int ChangeThreadPriority(int id, int prio);
int WakeupThread(int id);
int ResumeThread(int id);
void adxm_ShutdownUsrIdleThrd(void) {
    while (adxm_usridle_exit == 0) {
        adxm_usridle_loop = 1;
        ChangeThreadPriority(adxm_id_usridle, 1);
        WakeupThread(adxm_id_usridle);
        ResumeThread(adxm_id_usridle);
    }
    adxm_usridle_exit = 0;
    adxm_usridle_loop = 0;
    adxm_id_usridle = 0;
}
