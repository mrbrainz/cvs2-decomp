/* adxm/ADXPS2_Lock */
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK SVM_Lock();                                 /* extern */

void ADXPS2_Lock(void) {
    SVM_Lock();
}
