/* adxt_2F4EF0/ADXT_StartMem2 ee-gcc2.9-991111 -O2 */
typedef signed char s8;
typedef int s32;
typedef struct sj_obj *SJ;
typedef struct {
    s8 used;
    s8 stat;
    s8 pmode;
    s8 pad3[5];
    void *stm;
    s32 padC;
    SJ sjf;
    char pad14[0x84];
    s8 pst_ready;
} ADXT_OBJ;
char *volatile adxt_build;
void ADXT_Stop(ADXT_OBJ *adxt);
void ADXCRS_Lock(void);
void ADXCRS_Unlock(void);
void ADXERR_CallErrFunc1(const char *errstr);
void ADXERR_CallErrFunc2(const char *errstr, const char *info);
void adxt_start_stm(ADXT_OBJ *adxt, void *stm);
void adxt_start_sj(ADXT_OBJ *adxt, SJ sj);
SJ SJMEM_Create(void *data, s32 len);

extern const char D_003D85A0[];

void ADXT_StartMem2(ADXT_OBJ *adxt, void *adxdata, s32 datalen) {
    SJ sj;

    (void)adxt_build;
    ADXT_Stop(adxt);
    ADXCRS_Lock();
    sj = SJMEM_Create(adxdata, datalen);
    if (sj == 0) {
        ADXCRS_Unlock();
        ADXERR_CallErrFunc1(D_003D85A0);
    } else {
        adxt_start_sj(adxt, sj);
        adxt->pmode = 2;
        adxt->pst_ready = 0;
        ADXCRS_Unlock();
    }
}
