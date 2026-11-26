/* adxerr/ADXERR_CallErrFunc2 — ee-gcc2.9-991111 -O2 */
extern char *strncpy(char *, const char *, unsigned int);
extern char *strncat(char *, const char *, unsigned int);
extern void SVM_CallErr(const char *);
extern char adxerr_msg[];
void (*adxerr_func)(void *, const char *);
void *adxerr_obj;

void ADXERR_CallErrFunc2(const char *msg1, const char *msg2) {
    strncpy(adxerr_msg, msg1, 0xFF);
    strncat(adxerr_msg, msg2, 0xFF);
    if (adxerr_func != 0) {
        adxerr_func(adxerr_obj, adxerr_msg);
    }
    SVM_CallErr(adxerr_msg);
}
