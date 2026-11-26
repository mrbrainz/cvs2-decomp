/* adxerr/ADXERR_EntryErrFunc — ee-gcc2.9-991111 -O2 */
void (*adxerr_func)(void *obj, const char *msg);
void *adxerr_obj;

void SVM_SetCbErr(void (*func)(void *obj, const char *msg), void *obj);

void ADXERR_EntryErrFunc(void (*func)(void *obj, const char *msg), void *obj) {
    adxerr_func = func;
    adxerr_obj = obj;
    SVM_SetCbErr(func, obj);
}
