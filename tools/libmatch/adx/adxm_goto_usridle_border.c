/* adxm/adxm_goto_usridle_border — ee-gcc2.9-991111 -O2 */
typedef struct {
    int f_0[5];
    int f_14;
    int f_18;
} ADXM_TPRM;

void adxm_goto_svr_border(int, int);
int adxm_id_usridle;
extern ADXM_TPRM adxm_save_tprm;

void adxm_goto_usridle_border(void) {
    adxm_goto_svr_border(adxm_id_usridle, adxm_save_tprm.f_18);
}
