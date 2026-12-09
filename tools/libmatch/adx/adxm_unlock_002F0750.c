/* adxm/adxm_unlock_002F0750 ee-gcc2.9-991111 -O2 */
int adxm_lock_level;
volatile int adxm_id_safe;
int adxm_cur_prio;
int adxm_SuspendThread(int id);
int GetThreadId(void);
int ChangeThreadPriority(int id, int prio);
void adxm_unlock_002F0750(void) {
    adxm_lock_level--;
    if (adxm_lock_level == 0) {
        if (adxm_id_safe != 0) {
            adxm_SuspendThread(adxm_id_safe);
            adxm_id_safe;
        }
        ChangeThreadPriority(GetThreadId(), adxm_cur_prio);
    }
    if (adxm_lock_level < 0) adxm_lock_level = 0;
}
