/* adxstm/adxstm_sj_internal_error — ee-gcc2.9-991111 -O2 */
typedef int s32;

extern s32 adxstm_sj_internal_error_cnt;

void adxstm_sj_internal_error(void) {
    adxstm_sj_internal_error_cnt += 1;
}
