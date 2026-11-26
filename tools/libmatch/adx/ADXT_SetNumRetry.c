/* adxstm/ADXT_SetNumRetry — ee-gcc2.9-991111 -O2 */
typedef int s32;

extern s32 adxstmf_num_rtry;

void ADXT_SetNumRetry(s32 arg0) {
    adxstmf_num_rtry = arg0;
}
