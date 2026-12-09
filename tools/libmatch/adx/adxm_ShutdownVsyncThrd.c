/* adxm/adxm_ShutdownVsyncThrd ee-gcc2.9-991111 -O2 */
volatile long adxm_vsync_exit;
volatile long adxm_vsync_loop;
volatile int adxm_id_vsync;
int ChangeThreadPriority(int id, int prio);
int WakeupThread(int id);
int ResumeThread(int id);
void adxm_ShutdownVsyncThrd(void) {
    while (adxm_vsync_exit == 0) {
        adxm_vsync_loop = 1;
        ChangeThreadPriority(adxm_id_vsync, 1);
        WakeupThread(adxm_id_vsync);
        ResumeThread(adxm_id_vsync);
    }
    adxm_vsync_exit = 0;
    adxm_vsync_loop = 0;
    adxm_id_vsync = 0;
}
