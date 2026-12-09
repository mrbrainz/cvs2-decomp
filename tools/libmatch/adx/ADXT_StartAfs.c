/* adxt_2F4EF0/ADXT_StartAfs ee-gcc2.9-991111 -O2 */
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
void adxt_start_stm(ADXT_OBJ *adxt);
void adxt_start_sj(ADXT_OBJ *adxt, SJ sj);
SJ SJMEM_Create(void *data, s32 len);

extern const char D_003D8550[];
extern char D_0054FA90[];
s32 ADXF_GetFnameRangeEx(s32 ptid, s32 flid, char *fname, void **dir, s32 *ofst, s32 *nsct);
void *ADXSTM_OpenFileRangeExRt(char *fname, void *dir, s32 ofst, s32 nsct, SJ sj);
void ADXERR_ItoA2(s32 n1, s32 n2, char *buf, s32 len);

void ADXT_StartAfs(ADXT_OBJ *adxt, s32 ptid, s32 flid) {
    char msg[16];
    void *dir;
    s32 ofst;
    s32 nsct;

    (void)adxt_build;
    ADXT_Stop(adxt);
    ADXCRS_Lock();
    if (ADXF_GetFnameRangeEx(ptid, flid, D_0054FA90, &dir, &ofst, &nsct) == 0) {
        adxt->stm = ADXSTM_OpenFileRangeExRt(D_0054FA90, dir, ofst, nsct, adxt->sjf);
        if (adxt->stm == 0) {
            ADXCRS_Unlock();
            ADXERR_ItoA2(ptid, flid, msg, 16);
            ADXERR_CallErrFunc2(D_003D8550, msg);
            return;
        }
        adxt_start_stm(adxt);
        adxt->pst_ready = 0;
    }
    ADXCRS_Unlock();
}
