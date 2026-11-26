/* adxstm/ADXSTM_OpenFname — ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;

extern const char D_003D8458[];

s32 cvFsGetFileSize(const char *fname);
void *cvFsOpen(const char *fname, void *dir, s32 mode);
void ADXERR_CallErrFunc2(const char *errstr, const char *info);
void *ADXSTMF_CreateCvfsRt(void *cvfs, s32 ofst, s32 fsize, void *wk);
s32 ADXSTM_Seek(void *adxstm, s32 pos);

void *ADXSTM_OpenFname(const char *fname, void *wk) {
    s32 fsize;
    void *cvfs;
    void *stm;

    fsize = cvFsGetFileSize(fname);
    cvfs = cvFsOpen(fname, 0, 0);
    if (cvfs == 0) {
        ADXERR_CallErrFunc2(D_003D8458, fname);
        return 0;
    }
    stm = ADXSTMF_CreateCvfsRt(cvfs, 0, fsize, wk);
    if (stm != 0) {
        ADXSTM_Seek(stm, 0);
    }
    return stm;
}
