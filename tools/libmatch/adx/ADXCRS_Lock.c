/* adxcrs/ADXCRS_Lock ee-gcc2.9-991111 -O2 */
void SVM_Lock(void);
int adxcrs_lvl;

void ADXCRS_Lock(void) {
    if (adxcrs_lvl == 0) {
        SVM_Lock();
    }
    adxcrs_lvl++;
}
