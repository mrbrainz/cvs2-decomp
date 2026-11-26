/* adxm/ADXPS2_Unlock */
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK SVM_Unlock();                               /* extern */

void ADXPS2_Unlock(void) {
    SVM_Unlock();
}
