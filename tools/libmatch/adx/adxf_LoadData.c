/* adxf_2EE5E8/adxf_LoadData ee-gcc2.9-991111 -O2 -G0 */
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
void cvFsExecServer(void);
void ADXSTM_ExecServer(void);
void ADXF_ExecServer(void);
void adxf_wait_1ms(void);
int ADXF_GetStat(ADXF_OBJ *);
int ADXF_GetNumReadSct(ADXF_OBJ *);

int adxf_LoadData(ADXF_OBJ *adxf, int nsct, void *buf) {
    int i;

    for (i = 0; i < 10000; i++) {
        if (ADXF_ReadNw32(adxf, nsct, buf) > 0) break;
        cvFsExecServer();
        ADXSTM_ExecServer();
        ADXF_ExecServer();
        adxf_wait_1ms();
    }
    if (i == 10000) return 0;
    for (i = 0; i < 10000; i++) {
        cvFsExecServer();
        ADXSTM_ExecServer();
        ADXF_ExecServer();
        if (ADXF_GetStat(adxf) == 3) break;
        adxf_wait_1ms();
    }
    return ADXF_GetNumReadSct(adxf);
}
