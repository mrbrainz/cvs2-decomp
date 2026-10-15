typedef struct { char p[0xC]; int fsize_sct; } ADXF_OBJ;
extern char D_003D79C0[];
void ADXERR_CallErrFunc1(char *);
int ADXF_GetFsizeSct(ADXF_OBJ *adxf) {
    if (adxf == 0) { ADXERR_CallErrFunc1(D_003D79C0); return -3; }
    return adxf->fsize_sct;
}
