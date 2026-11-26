/* adxerr/ADXERR_Finish — ee-gcc2.9-991111 -O2 */
extern void *memset(void *, int, unsigned int);
extern char adxerr_msg[];
void (*adxerr_func)(void *, const char *);
void *adxerr_obj;

void ADXERR_Finish(void) {
    memset(adxerr_msg, 0, 0x100);
    adxerr_func = 0;
    adxerr_obj = 0;
}
