/* adxf_2EE5E8/ADXF_Stop ee-gcc2.9-991111 -O2 -G0 */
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
int ADXSTM_GetCurOfst(void *, int *);
void ADXSTM_Stop(void *);
int ADXSTM_Start(void *);
void ADXSTM_SetRdSct(void *, int);
void ADXSTM_SetEos(void *, int);
void ADXSTM_SetSj(void *, SJ *);
void ADXSTM_SetOfst(void *, int);
void ADXSTM_SetReqRdSize(void *, int);
extern char D_003D78F0[], D_003D7918[];

int ADXF_Stop(ADXF_OBJ *adxf) {
    int ofst;

    adxf_SetCmdHstry(5, 0, (int)adxf, -1, -1);
    if (adxf == 0) {
        ADXERR_CallErrFunc1(D_003D78F0);
        return -3;
    }
    if (adxf->stat == 1) return adxf->curpos;
    if (adxf->stat == 3) {
        adxf->stat = 1;
        return adxf->curpos;
    }
    if (adxf->stm == 0) {
        ADXERR_CallErrFunc1(D_003D7918);
        return -1;
    }
    ADXCRS_Lock();
    ADXSTM_Stop(adxf->stm);
    ADXSTM_GetCurOfst(adxf->stm, &ofst);
    adxf->nrdsct = ofst;
    adxf_CloseSjStm(adxf);
    adxf->stat = 1;
    ADXCRS_Unlock();
    adxf_SetCmdHstry(5, 1, (int)adxf, -1, -1);
    return adxf->curpos;
}
