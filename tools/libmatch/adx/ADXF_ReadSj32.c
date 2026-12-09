/* adxf_2EE5E8/ADXF_ReadSj32 ee-gcc2.9-991111 -O2 -G0 */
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
void ADXSTM_SetReqRdSize(void *, int);
extern char D_003D7790[], D_003D77B8[], D_003D77E8[];

int ADXF_ReadSj32(ADXF_OBJ *adxf, int nsct, SJ *sj) {
    int ret;

    if (adxf == 0) {
        ADXERR_CallErrFunc1(D_003D7790);
        return -3;
    }
    if (nsct < 0) {
        ADXERR_CallErrFunc1(D_003D77B8);
        return -3;
    }
    if (sj == 0) {
        ADXERR_CallErrFunc1(D_003D77E8);
        return -3;
    }
    if (adxf->stat == 2) return 0;
    ADXCRS_Lock();
    ret = adxf_read_sj32(adxf, nsct, sj);
    adxf->sjflag = 1;
    ADXCRS_Unlock();
    return ret;
}
