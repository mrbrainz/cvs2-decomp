/* adxt_2F36B0/ADXT_SetTimeMode — ee-gcc2.9-991111 -O2 */
int adxt_time_unit;
int adxt_time_mode;

void ADXT_SetTimeMode(int mode) {
    if (mode == 1) {
        adxt_time_unit = 5994;
    } else if (mode == 2) {
        adxt_time_unit = 5000;
    }
    adxt_time_mode = mode;
}
