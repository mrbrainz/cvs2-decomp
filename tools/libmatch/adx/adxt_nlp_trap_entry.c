/* adxt_2F5220/adxt_nlp_trap_entry ee-gcc2.9-991111 -O2 */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32;
typedef struct { char *data; s32 len; } SJCK;
typedef struct SJ_OBJ *SJ;
typedef struct {
    void *fn[5];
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
    char pad20[0x18];
    s32 svrfreq;
    s16 maxsct; s16 minsct; s16 outvol; s16 outpan[2]; char pad46[2];
    s32 maxdecsmpl; s32 lpcnt; s32 lp_skiplen;
    char pad54[0xC];
    s16 errcode; char pad62[2]; s32 decnsmpl; s16 ecnt_dec; s16 ecnt_ibuf;
    s8 lpflg; s8 autorcvr; char pad6E[2]; s8 wpflag; s8 rdyflag; s8 pause_flag; char pad73;
    void *amp; char pad78[0x14];
    s32 lesct; s32 trpnsmpl; char pad94[4]; s8 lnkflg; char pad99[3]; s32 tvofst; s32 svcnt;
} ADXT_OBJ;
typedef ADXT_OBJ *ADXT;

s32 ADX_DecodeFooter(char *, s32, s16 *); s32 ADX_ScanInfoCode(char *, s32, s16 *);
void SJ_SplitChunk(SJCK *, s32, SJCK *, SJCK *);
void ADXSJD_Stop(void *); void ADXSJD_Start(void *); void ADXSJD_ExecHndl(void *); s32 ADXSJD_GetStat(void *);
void ADXSJD_SetMaxDecSmpl(void *, s32); s32 ADXSJD_GetTotalNumSmpl(void *);
void ADXSJD_SetTrapNumSmpl(void *, s32); void ADXSJD_SetTrapCnt(void *, s32); void ADXSJD_SetTrapDtLen(void *, s32);
void adxt_nlp_trap_entry(ADXT adxt) {
    void *sjd = adxt->sjd;
    SJ sji = adxt->sji;
    SJCK ck1, ck1r, ck2, ck2r;
    s16 len1, len2;
    s16 ofst1, ofst2;
    char *data;
    s32 len;
    s32 ret1, ret2;

    if (adxt->lnkflg == 0) {
        return;
    }
    sji->vtbl->GetChunk(sji, 1, 0x7FFFFFFF, &ck1);
    sji->vtbl->GetChunk(sji, 1, 0x7FFFFFFF, &ck2);
    len = ck1.len;
    data = ck1.data;
    if (ADX_DecodeFooter(data, len, &len1) != 0) {
        adxt->lnkflg = 0;
        sji->vtbl->UngetChunk(sji, 1, &ck2);
        sji->vtbl->UngetChunk(sji, 1, &ck1);
        return;
    }
    ofst1 = len1;
    ret1 = ADX_ScanInfoCode(ck1.data + ofst1, ck1.len - ofst1, &len1);
    if (ret1 == 0) {
        ret2 = -1;
    } else {
        ret2 = ADX_ScanInfoCode(ck2.data, ck2.len, &len2);
    }
    ofst1 += len1;
    ofst2 = len2;
    if (ret1 != 0 && ret2 != 0) {
        sji->vtbl->UngetChunk(sji, 1, &ck2);
        sji->vtbl->UngetChunk(sji, 1, &ck1);
        adxt->lnkflg = 0;
        return;
    }
    if (ret1 == 0) {
        sji->vtbl->UngetChunk(sji, 1, &ck2);
        SJ_SplitChunk(&ck1, ofst1, &ck1, &ck1r);
        sji->vtbl->PutChunk(sji, 0, &ck1);
        sji->vtbl->UngetChunk(sji, 1, &ck1r);
    } else {
        sji->vtbl->PutChunk(sji, 0, &ck1);
        SJ_SplitChunk(&ck2, ofst2, &ck2, &ck2r);
        sji->vtbl->PutChunk(sji, 0, &ck2);
        sji->vtbl->UngetChunk(sji, 1, &ck2r);
    }
    ADXSJD_Stop(sjd);
    ADXSJD_Start(sjd);
    ADXSJD_ExecHndl(sjd);
    if (ADXSJD_GetStat(sjd) != 2) {
        adxt->lnkflg = 0;
        return;
    }
    ADXSJD_SetMaxDecSmpl(sjd, adxt->maxdecsmpl);
    ADXSJD_SetTrapNumSmpl(sjd, ADXSJD_GetTotalNumSmpl(sjd));
    ADXSJD_SetTrapDtLen(sjd, 0);
    ADXSJD_SetTrapCnt(sjd, 0);
}
