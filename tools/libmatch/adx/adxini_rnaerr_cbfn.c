void ADXERR_CallErrFunc1(const char *msg);

void adxini_rnaerr_cbfn(void *obj, const char *msg) {
    ADXERR_CallErrFunc1(msg);
}
