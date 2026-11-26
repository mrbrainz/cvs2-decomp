typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK ADXF_Close(s32);                            /* extern */
extern s32 adxf_flno;
extern s32 adxf_ldptnw_hn;
extern s32 adxf_ldptnw_ptid;

void adxf_CloseLdptnwHn(void) {
    ADXF_Close(adxf_ldptnw_hn);
    adxf_ldptnw_hn = 0;
    adxf_ldptnw_ptid = -1;
    adxf_flno = 0;
}
