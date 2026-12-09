/* adxm/ADXPS2_ResumeIdleThrd ee-gcc2.9-991111 -O2 */
volatile int adxm_id_mwidle;
volatile int adxm_id_usridle;
int adxm_IsSetupThrdEx(void);
int adxm_ResumeThread(int id);
void adxm_WakeupThread(int id);
void ADXPS2_ResumeIdleThrd(void) {
    if (adxm_ResumeThread(adxm_id_mwidle) == adxm_id_mwidle) {
        adxm_WakeupThread(adxm_id_mwidle);
    }
    if (adxm_IsSetupThrdEx() == 1) {
        if (adxm_ResumeThread(adxm_id_usridle) == adxm_id_usridle) {
            adxm_WakeupThread(adxm_id_usridle);
        }
    }
}
