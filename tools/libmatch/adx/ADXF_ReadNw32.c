/* adxf_2EE5E8/ADXF_ReadNw32 ee-gcc2.9-991111 -O2 -G0 */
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
extern char D_003D7810[], D_003D7838[], D_003D7868[], D_003D7890[];
extern int adxf_ocbi_fg;
SJ *SJRBF_Create(void *, int, int);
void ADXF_Ocbi(void *, int);

int ADXF_ReadNw32(ADXF_OBJ *adxf, int nsct, void *buf) {
    SJ *sj;
    int size;
    int ret;

    adxf_SetCmdHstry(4, 0, (int)adxf, nsct, (int)buf);
    if (adxf == 0) {
        ADXERR_CallErrFunc1(D_003D7810);
        return -3;
    }
    if (nsct < 0) {
        ADXERR_CallErrFunc1(D_003D7838);
        return -3;
    }
    if (buf == 0) {
        ADXERR_CallErrFunc1(D_003D7868);
        return -3;
    }
    if (adxf->stat == 2) return 0;
    if (adxf->sj != 0) {
        ADXERR_CallErrFunc1(D_003D7890);
        return -1;
    }
    size = nsct * 2048;
    sj = SJRBF_Create(buf, size, 0);
    if (sj == 0) return -2;
    adxf->bufsize = size;
    adxf->buf = buf;
    ADXCRS_Lock();
    if (adxf_ocbi_fg == 1) ADXF_Ocbi(adxf->buf, adxf->bufsize);
    ret = adxf_read_sj32(adxf, nsct, sj);
    if (ret <= 0) {
        sj->vtbl->Destroy(sj);
    } else {
        adxf->sj = sj;
    }
    adxf->sjflag = 0;
    ADXCRS_Unlock();
    adxf_SetCmdHstry(4, 1, (int)adxf, nsct, (int)buf);
    return ret;
}
