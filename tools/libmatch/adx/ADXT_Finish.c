/* adxt_2F0540/ADXT_Finish — ee-gcc2.9-991111 -O2 */
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK ADXCRS_Lock();                              /* extern */
M2C_UNK ADXCRS_Unlock();                            /* extern */
M2C_UNK ADXERR_Finish();                            /* extern */
M2C_UNK ADXF_Finish();                              /* extern */
M2C_UNK ADXRNA_Finish();                            /* extern */
M2C_UNK ADXSJD_Finish();                            /* extern */
M2C_UNK ADXSTM_Finish();                            /* extern */
M2C_UNK LSC_Finish();                               /* extern */
M2C_UNK SJMEM_Finish();                             /* extern */
M2C_UNK SJRBF_Finish();                             /* extern */
M2C_UNK SJUNI_Finish();                             /* extern */
M2C_UNK SVM_DelCbSvr(M2C_UNK, s32);                 /* extern */
M2C_UNK SVM_Finish();                               /* extern */
extern s32 adxt_init_cnt;
extern s32 adxt_svr_id;

void ADXT_Finish(void) {
    s32 temp_v0;

    temp_v0 = adxt_init_cnt - 1;
    adxt_init_cnt = temp_v0;
    if (temp_v0 == 0) {
        ADXCRS_Lock();
        SVM_DelCbSvr(2, adxt_svr_id);
        SVM_Finish();
        LSC_Finish();
        ADXCRS_Unlock();
        ADXRNA_Finish();
        ADXCRS_Lock();
        ADXF_Finish();
        ADXSJD_Finish();
        ADXSTM_Finish();
        ADXERR_Finish();
        SJMEM_Finish();
        SJRBF_Finish();
        SJUNI_Finish();
        ADXCRS_Unlock();
    }
}
