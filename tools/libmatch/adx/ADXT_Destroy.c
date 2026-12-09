/* adxt_2F36B0/ADXT_Destroy ee-gcc2.9-991111 -O2 */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { char *data; s32 len; } SJCK;
typedef struct SJ_OBJ *SJ;
typedef struct {
    void *fn[3];
    void (*Destroy)(SJ);
    void *fn10;
    void (*Reset)(SJ);
    void (*GetChunk)(SJ, s32, s32, SJCK *);
    void (*UngetChunk)(SJ, s32, SJCK *);
    void (*PutChunk)(SJ, s32, SJCK *);
    s32 (*GetNumData)(SJ, s32);
} SJ_IF;
struct SJ_OBJ { SJ_IF *vtbl; };
typedef struct {
    s8 used; s8 stat; s8 pmode; s8 maxnch;
    void *sjd; void *stm; void *rna; SJ sjf; SJ sji; SJ sjo[2];
    char *ibuf; s32 ibuflen; s32 ibufxlen; s16 *obuf; s32 obufsize; s32 obufdist;
    s32 svrfreq;
    s16 maxsct; s16 minsct; s16 outvol; s16 outpan[2]; char pad46[2];
    s32 maxdecsmpl; s32 lpcnt; s32 lp_skiplen;
    s32 x54; s32 x58; s32 x5C;
    s16 errcode; char pad62[2]; s32 decnsmpl; s16 ecnt_dec; s16 ecnt_ibuf;
    s8 lpflg; s8 autorcvr; char pad6E[2]; s8 wpflag; s8 rdyflag; s8 pause_flag; char pad73;
    void *amp; SJ ampsji[2]; SJ ampsjo[2]; s32 time_ofst;
    s32 lesct; s32 trpnsmpl; void *lsc; s8 lnkflg; char pad99[3]; s32 tvofst; s32 svcnt;
} ADXT_OBJ;
typedef ADXT_OBJ *ADXT;

void *memset(void *, int, u32); void ADXT_DetachAhx(ADXT); void ADXT_Stop(ADXT); void ADXRNA_Destroy(void *); void ADXSJD_Destroy(void *);
void ADXSTM_Close(void *); void LSC_Destroy(void *); void ADXAMP_Destroy(void *); void ADXCRS_Lock(void); void ADXCRS_Unlock(void);

void ADXT_Destroy(ADXT adxt) {
    s32 i;

    if (adxt != 0) {
        ADXT_DetachAhx(adxt);
        if (adxt->used == 1) {
            ADXT_Stop(adxt);
        }
        if (adxt->rna != 0) {
            ADXRNA_Destroy(adxt->rna);
        }
        if (adxt->sjd != 0) {
            ADXSJD_Destroy(adxt->sjd);
        }
        if (adxt->stm != 0) {
            ADXSTM_Close(adxt->stm);
        }
        ADXCRS_Lock();
        if (adxt->lsc != 0) {
            LSC_Destroy(adxt->lsc);
        }
        if (adxt->sjf != 0) {
            adxt->sjf->vtbl->Destroy(adxt->sjf);
        }
        for (i = 0; i < adxt->maxnch; i++) {
            if (adxt->sjo[i] != 0) {
                adxt->sjo[i]->vtbl->Destroy(adxt->sjo[i]);
            }
            if (adxt->ampsji[i] != 0) {
                adxt->ampsji[i]->vtbl->Destroy(adxt->ampsji[i]);
            }
            if (adxt->ampsjo[i] != 0) {
                adxt->ampsjo[i]->vtbl->Destroy(adxt->ampsjo[i]);
            }
        }
        if (adxt->amp != 0) {
            ADXAMP_Destroy(adxt->amp);
        }
        memset(adxt, 0, sizeof(ADXT_OBJ));
        adxt->used = 0;
        ADXCRS_Unlock();
    }
}
