/* adxt_2F36B0/ADXT_GetTime ee-gcc2.9-991111-01 -O2 */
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

s32 ADXSJD_GetOutBps(void *); s32 ADXSJD_GetSfreq(void *); s32 ADXSJD_GetTotalNumSmpl(void *);
void ADXRNA_GetTime(void *, s32 *, s32 *); void ADXT_GetTimeSfreq2(ADXT, s32 *, s32 *);
s32 adxt_time_mode; s32 adxt_time_unit; s32 adxt_vsync_cnt; float adxt_diff_av;

void ADXT_GetTime(ADXT adxt, s32 *ncount, s32 *tscale) {
    s32 nsmpl, sfreq;

    if (adxt_time_mode == 0) {
        ADXT_GetTimeSfreq2(adxt, ncount, tscale);
        return;
    }
    adxt_diff_av = 0;
    if (adxt->stat == 3 || adxt->stat == 4) {
        if (adxt->pause_flag == 0) {
            *ncount = (adxt_vsync_cnt - adxt->svcnt) * 100 + adxt->tvofst;
        } else {
            *ncount = adxt->tvofst;
        }
        ADXT_GetTimeSfreq2(adxt, &nsmpl, &sfreq);
        adxt_diff_av = ((float)nsmpl / (float)sfreq - (float)*ncount / (float)adxt_time_unit) * 1000.0f;
        if (adxt_diff_av > 60.0f || adxt_diff_av < -60.0f) {
            ADXRNA_GetTime(adxt->rna, &nsmpl, &sfreq);
            adxt->svcnt = adxt_vsync_cnt;
            adxt->tvofst = (float)nsmpl / (float)sfreq * (float)adxt_time_unit;
        }
    } else if (adxt->stat == 5) {
        nsmpl = ADXSJD_GetTotalNumSmpl(adxt->sjd);
        sfreq = ADXSJD_GetSfreq(adxt->sjd);
        nsmpl *= 16 / ADXSJD_GetOutBps(adxt->sjd);
        *ncount = (float)nsmpl / (float)sfreq * (float)adxt_time_unit;
        *ncount += adxt->tvofst + 1;
    } else {
        *ncount = 0;
    }
    *ncount += adxt->time_ofst;
    *tscale = adxt_time_unit;
}
