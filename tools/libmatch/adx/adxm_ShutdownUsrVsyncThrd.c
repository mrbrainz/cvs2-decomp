/* adxm/adxm_ShutdownUsrVsyncThrd ee-gcc2.9-991111 -O2 */
volatile long adxm_usrvsync_exit;
volatile long adxm_usrvsync_loop;
volatile int adxm_id_usrvsync;
int ChangeThreadPriority(int id, int prio);
int WakeupThread(int id);
int ResumeThread(int id);
void adxm_ShutdownUsrVsyncThrd(void) {
    while (adxm_usrvsync_exit == 0) {
        adxm_usrvsync_loop = 1;
        ChangeThreadPriority(adxm_id_usrvsync, 1);
        WakeupThread(adxm_id_usrvsync);
        ResumeThread(adxm_id_usrvsync);
    }
    adxm_usrvsync_exit = 0;
    adxm_usrvsync_loop = 0;
    adxm_id_usrvsync = 0;
}
