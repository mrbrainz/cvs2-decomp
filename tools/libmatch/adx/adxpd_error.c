/* adxpd/adxpd_error — ee-gcc2.9-991111 -O2 */
typedef int s32;

extern s32 adxpd_internal_error;

void adxpd_error(void) {
    adxpd_internal_error = 1;
}
