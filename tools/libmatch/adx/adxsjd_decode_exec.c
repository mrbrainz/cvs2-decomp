/* adxsjd/adxsjd_decode_exec */
typedef short s16;
typedef int s32;
typedef s32 M2C_UNK;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))

M2C_UNK ADXB_ExecHndl(void *);                      /* extern */
s32 ADXB_GetStat(void *);                           /* extern */
M2C_UNK adxsjd_decexec_ahx(void *);                 /* extern */
M2C_UNK adxsjd_decexec_end(void *);                 /* extern */
M2C_UNK adxsjd_decexec_start(void *);               /* extern */

void adxsjd_decode_exec(void *arg0) {
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 4);
    if (ADXB_GetStat(temp_s0) == 0) {
        adxsjd_decexec_start(arg0);
    }
    ADXB_ExecHndl(temp_s0);
    if (ADXB_GetStat(temp_s0) == 3) {
        adxsjd_decexec_end(arg0);
    }
    if (M2C_FIELD(temp_s0, s16 *, 0xA8) == 0xA) {
        adxsjd_decexec_ahx(arg0);
    }
}
