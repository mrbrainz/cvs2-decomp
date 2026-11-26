/* adxb_2EB1C8/ADXB_ExecOneAu */
typedef short s16;
typedef int s32;
typedef s32 M2C_UNK;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))

M2C_UNK ADXB_ExecOneAu16();                         /* extern */
M2C_UNK ADXB_ExecOneAu8();                          /* extern */
M2C_UNK ADXB_ExecOneAuUlaw();                       /* extern */

void ADXB_ExecOneAu(void *arg0) {
    s16 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s16 *, 0xAA);
    if (temp_v1 == 2) {
        ADXB_ExecOneAuUlaw();
        return;
    }
    if (temp_v1 == 1) {
        ADXB_ExecOneAu8();
        return;
    }
    ADXB_ExecOneAu16();
}
