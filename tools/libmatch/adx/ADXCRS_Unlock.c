/* adxcrs/ADXCRS_Unlock — ee-gcc2.9-991111 -O2 */
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK SVM_Unlock();                               /* extern */
s32 adxcrs_lvl;

void ADXCRS_Unlock(void) {
    s32 temp_v0;

    temp_v0 = adxcrs_lvl - 1;
    adxcrs_lvl = temp_v0;
    if (temp_v0 == 0) {
        SVM_Unlock();
    }
}
