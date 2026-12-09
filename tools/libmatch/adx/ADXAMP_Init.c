/* adxamp/ADXAMP_Init ee-gcc2.9-991111 -O2 */
extern void *memset(void *, int, unsigned int);
extern char adxamp_obj[];
int adxsmp_init_cnt;

void ADXAMP_Init(void) {
    if (adxsmp_init_cnt == 0) {
        memset(adxamp_obj, 0, 0x180);
    }
    adxsmp_init_cnt++;
}
