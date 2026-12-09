/* adxt_2F4EF0/ADXT_StartMemIdx ee-gcc2.9-991111 -O2 */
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

#define SWAP32(x) (((((x) >> 24) & 0xFF) | ((x) << 24)) | ((((x) << 8) & 0xFF0000) | (((x) >> 8) & 0xFF00)))
typedef struct {
    s32 ofst;
    s32 size;
} AFS_ENT;
extern const char D_003D85D0[];

void ADXT_StartMemIdx(ADXT_OBJ *adxt, AFS_ENT *afs, s32 idx) {
    SJ sj;

    (void)adxt_build;
    ADXT_Stop(adxt);
    if (idx < SWAP32(afs[0].size) && idx >= 0) {
        ADXCRS_Lock();
        sj = SJMEM_Create((char *)afs + SWAP32(afs[idx + 1].ofst), 0x40000000);
        if (sj == 0) {
            ADXCRS_Unlock();
            ADXERR_CallErrFunc1(D_003D85D0);
        } else {
            adxt_start_sj(adxt, sj);
            adxt->pmode = 2;
            adxt->pst_ready = 0;
            ADXCRS_Unlock();
        }
    }
}
