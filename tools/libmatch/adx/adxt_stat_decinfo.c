/* adxt_2F5220/adxt_stat_decinfo ee-gcc2.9-991111 -O2 */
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

s32 ADXSJD_GetStat(void *); s32 ADXSJD_GetNumChan(void *); s32 ADXSJD_GetSfreq(void *); s32 ADXSJD_GetNumLoop(void *);
s32 ADXSJD_GetBlkSmpl(void *); s32 ADXSJD_GetLpEndOfst(void *); s32 ADXSJD_GetLpEndPos(void *); s32 ADXSJD_GetTotalNumSmpl(void *);
s32 ADXSJD_GetOutBps(void *); s32 ADXSJD_GetFormat(void *); void *ADXSJD_GetSpsdInfo(void *);
void ADXSJD_SetMaxDecSmpl(void *, s32); void ADXSJD_SetTrapNumSmpl(void *, s32); void ADXSJD_SetTrapDtLen(void *, s32);
void ADXSJD_SetTrapCnt(void *, s32); void ADXSJD_EntryTrapFunc(void *, void (*)(ADXT), void *);
void ADXSTM_SetEos(void *, s32); void ADXSTM_EntryEosFunc(void *, void (*)(ADXT), void *);
void ADXRNA_SetBitPerSmpl(void *, s32); void ADXRNA_SetSfreq(void *, s32); void ADXRNA_SetNumChan(void *, s32);
void ADXRNA_SetTotalNumSmpl(void *, s32); void ADXRNA_SetOutVol(void *, s32); void ADXRNA_SetStmHdInfo(void *, void *);
void ADXRNA_SetTransSw(void *, s32); void ADXAMP_SetSfreq(void *, s32);
void ADXERR_ItoA2(s32, s32, char *, s32); void ADXERR_CallErrFunc2(const char *, const char *);
void ADXT_Stop(ADXT); void adxt_set_outpan(ADXT); void adxt_eos_entry(ADXT); void adxt_trap_entry(ADXT); void adxt_nlp_trap_entry(ADXT);
void adxt_stat_decinfo(ADXT adxt) {
    void *sjd = adxt->sjd;
    s32 sctsize = 0x800;
    s32 nch, sfreq, nloop, blk, ofst, total;
    char msg[32];

    if (ADXSJD_GetStat(sjd) != 2) {
        return;
    }
    nch = ADXSJD_GetNumChan(sjd);
    if (nch > adxt->maxnch) {
        ADXERR_ItoA2(nch, adxt->maxnch, msg, 16);
        ADXERR_CallErrFunc2("E9081001 adxt_stat_decinfo: can't play this number of channels", msg);
        ADXT_Stop(adxt);
        return;
    }
    sfreq = ADXSJD_GetSfreq(sjd);
    nloop = ADXSJD_GetNumLoop(sjd);
    if (nloop > 0) {
        adxt->maxdecsmpl = sfreq / adxt->svrfreq * 3;
    } else {
        adxt->maxdecsmpl = sfreq / adxt->svrfreq * 3 / 2;
    }
    blk = ADXSJD_GetBlkSmpl(sjd) * 2;
    adxt->maxdecsmpl = (adxt->maxdecsmpl + blk) / blk * blk;
    ADXSJD_SetMaxDecSmpl(sjd, adxt->maxdecsmpl);
    if (nloop > 0) {
        if (adxt->pmode == 2) {
            adxt->lp_skiplen = 0;
        } else {
            ofst = ADXSJD_GetLpEndOfst(sjd);
            adxt->lp_skiplen = (sctsize - ofst % sctsize) % sctsize;
            adxt->lesct = (ofst + 0x7FF) / sctsize;
            ADXSTM_SetEos(adxt->stm, adxt->lesct);
            ADXSTM_EntryEosFunc(adxt->stm, adxt_eos_entry, adxt);
        }
        adxt->trpnsmpl = ADXSJD_GetLpEndPos(sjd);
        ADXSJD_SetTrapNumSmpl(sjd, adxt->trpnsmpl);
        ADXSJD_SetTrapDtLen(sjd, 0);
        ADXSJD_SetTrapCnt(sjd, 0);
        ADXSJD_EntryTrapFunc(sjd, adxt_trap_entry, adxt);
    } else {
        if (adxt->stm != 0) {
            ADXSTM_SetEos(adxt->stm, 0x7FFFFFFF);
        }
        ADXSJD_SetTrapNumSmpl(sjd, ADXSJD_GetTotalNumSmpl(sjd));
        ADXSJD_SetTrapDtLen(sjd, 0);
        ADXSJD_SetTrapCnt(sjd, 0);
        ADXSJD_EntryTrapFunc(sjd, adxt_nlp_trap_entry, adxt);
    }
    sfreq = ADXSJD_GetSfreq(sjd);
    nch = ADXSJD_GetNumChan(sjd);
    total = ADXSJD_GetTotalNumSmpl(sjd);
    ADXRNA_SetBitPerSmpl(adxt->rna, ADXSJD_GetOutBps(sjd));
    ADXRNA_SetSfreq(adxt->rna, sfreq);
    ADXRNA_SetNumChan(adxt->rna, nch);
    ADXRNA_SetTotalNumSmpl(adxt->rna, total);
    ADXRNA_SetOutVol(adxt->rna, adxt->outvol);
    adxt_set_outpan(adxt);
    if (adxt->amp != 0) {
        ADXAMP_SetSfreq(adxt->amp, sfreq);
    }
    if (ADXSJD_GetFormat(sjd) == 2) {
        ADXRNA_SetStmHdInfo(adxt->rna, ADXSJD_GetSpsdInfo(sjd));
    }
    ADXRNA_SetTransSw(adxt->rna, 1);
    adxt->stat = 2;
}
