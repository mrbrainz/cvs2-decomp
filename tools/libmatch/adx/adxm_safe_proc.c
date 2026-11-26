/* adxm/adxm_safe_proc — ee-gcc2.9-991111 -O2 */
volatile long adxm_safe_loop;
volatile long adxm_safe_cnt;
volatile long adxm_safe_exit;

void adxm_safe_trap(void);
void ExitDeleteThread(void);

void adxm_safe_proc(void) {
    while (adxm_safe_loop == 0) {
        adxm_safe_cnt++;
        adxm_safe_trap();
    }
    adxm_safe_exit = 1;
    ExitDeleteThread();
}
