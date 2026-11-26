/* adxt_2F4EF0/ADXT_StartFname — ee-gcc2.9-991111 -O2 */
typedef signed char s8;
typedef int s32;

typedef struct {
    char pad0[0x8];
    void *stm;
    s32 padC;
    void *stm_wk;
    char pad14[0x84];
    s8 pst_ready;
} ADXT_OBJ;

char * volatile adxt_build;
extern const char D_003D8578[];

void ADXT_Stop(ADXT_OBJ *adxt);
void ADXCRS_Lock(void);
void ADXCRS_Unlock(void);
void *ADXSTM_OpenFname(const char *fname, void *wk);
void ADXERR_CallErrFunc2(const char *errstr, const char *info);
void adxt_start_stm(ADXT_OBJ *adxt);

void ADXT_StartFname(ADXT_OBJ *adxt, const char *fname) {
    void *stm;

    (void)adxt_build;
    ADXT_Stop(adxt);
    ADXCRS_Lock();
    stm = ADXSTM_OpenFname(fname, adxt->stm_wk);
    adxt->stm = stm;
    if (stm == 0) {
        ADXCRS_Unlock();
        ADXERR_CallErrFunc2(D_003D8578, fname);
    } else {
        adxt_start_stm(adxt);
        adxt->pst_ready = 0;
    }
    ADXCRS_Unlock();
}
