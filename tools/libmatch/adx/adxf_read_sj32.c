/* adxf_2EE5E8/adxf_read_sj32 ee-gcc2.9-991111 -O2 -G0 */
typedef struct SJ { struct { void *fn[3]; void (*Destroy)(struct SJ *); } *vtbl; } SJ;
typedef struct {
    signed char used;
    signed char stat;
    signed char sjflag;
    void *stm;
    SJ *sj;
    int fnsct;
    int fsize;
    int curpos;
    int rdofst;
    int nreqsct;
    int nrdsct;
    void *buf;
    int bufsize;
    int reqrdsct;
    int ofst;
    char fname[0x104];
} ADXF_OBJ;
extern ADXF_OBJ adxf_obj[16];
void ADXERR_CallErrFunc1(const char *);
void ADXCRS_Lock(void);
void ADXCRS_Unlock(void);
void adxf_SetCmdHstry(int, int, int, int, int);
void adxf_CloseSjStm(ADXF_OBJ *);
int ADXF_Stop(ADXF_OBJ *);
int adxf_read_sj32(ADXF_OBJ *, int, SJ *);
int ADXF_ReadNw32(ADXF_OBJ *, int, void *);
void *ADXSTM_OpenFnameEx(const char *, void *, int);
void *ADXSTM_OpenFileRangeEx(const char *, void *, int, int, int);
int ADXSTM_GetFileLen(void *);
int ADXSTM_GetStat(void *);
void ADXSTM_GetCurOfst(void *, int *);
void ADXSTM_Stop(void *);
int ADXSTM_Start(void *);
void ADXSTM_SetRdSct(void *, int);
void ADXSTM_SetEos(void *, int);
void ADXSTM_SetSj(void *, SJ *);
void ADXSTM_SetOfst(void *, int);
int ADXSTM_SetReqRdSize(void *, int);

int adxf_read_sj32(ADXF_OBJ *adxf, int nsct, SJ *sj) {
    int ret;

    if (ADXSTM_GetStat(adxf->stm) != 1) ADXSTM_Stop(adxf->stm);
    ADXCRS_Lock();
    adxf->rdofst = adxf->ofst + adxf->curpos;
    adxf->nrdsct = 0;
    adxf->nreqsct = nsct < adxf->fnsct - adxf->curpos ? nsct : adxf->fnsct - adxf->curpos;
    if (adxf->nreqsct == 0) {
        adxf->stat = 3;
        ret = 0;
    } else {
        ADXSTM_SetRdSct(adxf->stm, adxf->nreqsct);
        ADXSTM_SetEos(adxf->stm, -1);
        ADXSTM_SetSj(adxf->stm, sj);
        ADXSTM_SetOfst(adxf->stm, adxf->ofst + adxf->curpos);
        ADXSTM_SetReqRdSize(adxf->stm, adxf->reqrdsct);
        adxf->stat = 2;
        ADXSTM_Start(adxf->stm);
        ret = adxf->nreqsct;
    }
    ADXCRS_Unlock();
    return ret;
}
