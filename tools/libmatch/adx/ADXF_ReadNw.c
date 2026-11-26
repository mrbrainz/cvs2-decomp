extern char D_003D78B8[];
void ADXERR_CallErrFunc1(const char *msg);
int ADXF_ReadNw32(void *adxf, int nsct, void *buf);

int ADXF_ReadNw(void *adxf, int nsct, void *buf) {
    if ((unsigned int)buf & 0x3F) {
        ADXERR_CallErrFunc1(D_003D78B8);
        return -3;
    }
    return ADXF_ReadNw32(adxf, nsct, buf);
}
