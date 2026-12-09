/* adxt_2F36B0/ADXT_Pause ee-gcc2.9-991111-01 -O2 -Wa,-mips4 */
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

typedef struct { void *p[3]; void *sjx; } DTX_OBJ;
typedef struct { void *p[2]; DTX_OBJ *dtx[2]; } RNA_OBJ;
void ADXCRS_Lock(void); void ADXCRS_Unlock(void); s32 ADXT_GetNumChan(ADXT); s32 ADXT_GetStat(ADXT);
void ADXRNA_SetTransSw(void *, s32); void ADXRNA_SetPlaySw(void *, s32); void ADXRNA_GetTime(void *, s32 *, s32 *);
void ADXSJD_Stop(void *); void ADXSTM_Stop(void *); void ADXSTM_Close(void *);
SJ PS2RNA_GetSjiop(void *, s32); SJ PS2RNA_GetSjtmp(void *, s32); void SJRMT_Reset(SJ); void SJX_Reset(void *);
s32 adxt_time_unit; s32 adxt_vsync_cnt;

static inline void adxt_reset_rna(ADXT adxt) {
    RNA_OBJ *rna = adxt->rna;
    s32 nch = ADXT_GetNumChan(adxt);
    s32 i;
    SJ sj;

    for (i = 0; i < nch; i++) {
        SJRMT_Reset(PS2RNA_GetSjiop(rna, i));
    }
    for (i = 0; i < nch; i++) {
        SJX_Reset(rna->dtx[i]->sjx);
    }
    for (i = 0; i < nch; i++) {
        sj = PS2RNA_GetSjtmp(rna, i);
        sj->vtbl->Reset(sj);
    }
}

void ADXT_Pause(ADXT adxt, s32 sw) {
    s32 ncount, tscale;
    s32 stat;

    stat = ADXT_GetStat(adxt);
    if (sw == adxt->pause_flag) {
        return;
    }
    ADXCRS_Lock();
    adxt->pause_flag = sw;
    if (stat == 3 || stat == 4) {
        if (sw == 1) {
            ADXRNA_SetTransSw(adxt->rna, 0);
            adxt_reset_rna(adxt);
            ADXRNA_SetPlaySw(adxt->rna, 0);
            ADXRNA_SetTransSw(adxt->rna, 1);
            ADXRNA_GetTime(adxt->rna, &ncount, &tscale);
            adxt->tvofst = (float)ncount / (float)tscale * (float)adxt_time_unit;
        } else {
            ADXRNA_SetPlaySw(adxt->rna, 1);
            ADXRNA_GetTime(adxt->rna, &ncount, &tscale);
            adxt->svcnt = adxt_vsync_cnt;
            adxt->tvofst = (float)ncount / (float)tscale * (float)adxt_time_unit;
        }
    }
    ADXCRS_Unlock();
}
