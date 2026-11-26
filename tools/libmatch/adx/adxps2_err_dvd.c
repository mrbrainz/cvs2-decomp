void ADXERR_CallErrFunc1(const char *msg);

void adxps2_err_dvd(void *obj, const char *msg) {
    ADXERR_CallErrFunc1(msg);
}
