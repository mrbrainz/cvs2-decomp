/* adxerr/ADXERR_CallErrFunc1 — ee-gcc2.9-991111 -O2 */
extern char *strncpy(char *, const char *, unsigned int);
extern void SVM_CallErr(const char *);
extern char adxerr_msg[];
void (*adxerr_func)(void *, const char *);
void *adxerr_obj;

void ADXERR_CallErrFunc1(const char *msg) {
    strncpy(adxerr_msg, msg, 0xFF);
    if (adxerr_func != 0) {
        adxerr_func(adxerr_obj, adxerr_msg);
    }
    SVM_CallErr(adxerr_msg);
}
