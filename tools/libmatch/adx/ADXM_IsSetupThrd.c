/* adxm/ADXM_IsSetupThrd — ee-gcc2.9-991111 -O2 */
typedef int s32;

extern s32 adxm_init_level;

s32 ADXM_IsSetupThrd(void) {
    return adxm_init_level != 0;
}
