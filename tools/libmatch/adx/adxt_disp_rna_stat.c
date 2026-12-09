/* adxt_2F36B0/adxt_disp_rna_stat ee-gcc2.9-991111 -O2 -G0 */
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

SJ PS2RNA_GetSjiop(void *, s32); SJ PS2RNA_GetSjtmp(void *, s32); s32 SJRMT_GetNumData(SJ, s32);
int printf(const char *, ...);

void adxt_disp_rna_stat(ADXT adxt) {
    void *rna = adxt->rna;
    SJ sjiop, sjtmp;
    s32 ntmp0, ntmp1, niop0, niop1;

    sjiop = PS2RNA_GetSjiop(rna, 0);
    sjtmp = PS2RNA_GetSjtmp(rna, 0);
    ntmp1 = sjtmp->vtbl->GetNumData(sjtmp, 1);
    ntmp0 = sjtmp->vtbl->GetNumData(sjtmp, 0);
    niop1 = SJRMT_GetNumData(sjiop, 1);
    niop0 = SJRMT_GetNumData(sjiop, 0);
    printf("ntmp0=%4d, ntmp2=%4d, sum=%4d\n", ntmp1, ntmp0, ntmp1 + ntmp0);
    printf("niop0=%4d, niop2=%4d, sum=%4d\n", niop1, niop0, niop1 + niop0);
    printf("stat=%4d, ttl=%4d\n", adxt->stat, ntmp1 + ntmp0 + niop1 + niop0);
}
