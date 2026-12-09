/* adxm/ADXPS2_ExecVint ee-gcc2.9-991111 -O2 */
volatile int adxps2_exec_vint;
int adxm_init_level;
volatile int adxm_vsyncproc_exec_flag;
volatile int adxm_id_vsync;
volatile int adxm_id_usrvsync;
volatile long adxm_vint_cnt;
int (*adxm_old_cbf)(int);

void adxm_iWakeupThread(int id);
int adxm_IsSetupThrdEx(void);
void SVM_ExecSvrVint(void);

int ADXPS2_ExecVint(int ch) {
    if (adxps2_exec_vint == 0) {
        adxps2_exec_vint = 1;
        if (adxm_init_level > 0) {
            if (adxm_vsyncproc_exec_flag != 1) {
                adxm_iWakeupThread(adxm_id_vsync);
            }
            if (adxm_IsSetupThrdEx() == 1) {
                adxm_iWakeupThread(adxm_id_usrvsync);
            }
            adxm_vint_cnt++;
        }
        SVM_ExecSvrVint();
        adxps2_exec_vint = 0;
    }
    if (adxm_old_cbf != 0) {
        return adxm_old_cbf(ch);
    }
    return 0;
}
