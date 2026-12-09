/* adxf_2EE5E8/ADXF_Seek ee-gcc2.9-991111 -O2 -G0 */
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
extern char D_003D7948[], D_003D7970[];

int ADXF_Seek(ADXF_OBJ *adxf, int pos, int type) {
    adxf_SetCmdHstry(6, 0, (int)adxf, pos, type);
    if (adxf == 0) {
        ADXERR_CallErrFunc1(D_003D7948);
        return -3;
    }
    if (adxf->stat == 2) ADXF_Stop(adxf);
    if (type == 0) {
        adxf->curpos = pos;
    } else if (type == 1) {
        adxf->curpos += pos;
    } else if (type == 2) {
        adxf->curpos = adxf->fnsct + pos;
    } else {
        ADXERR_CallErrFunc1(D_003D7970);
        return -3;
    }
    if (adxf->curpos < 0) {
        adxf->curpos = 0;
    } else if (adxf->curpos > adxf->fnsct) {
        adxf->curpos = adxf->fnsct;
    }
    adxf_SetCmdHstry(6, 1, (int)adxf, pos, type);
    return adxf->curpos;
}
