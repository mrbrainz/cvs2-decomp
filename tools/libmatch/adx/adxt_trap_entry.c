/* adxt_2F5220/adxt_trap_entry ee-gcc2.9-991111 -O2 */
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

s32 ADXSJD_GetLpStartPos(void *); s32 ADXSJD_GetLpStartOfst(void *); s32 ADXSJD_GetLpEndPos(void *);
void ADXSJD_SetTrapNumSmpl(void *, s32); void ADXSJD_SetTrapCnt(void *, s32); void ADXSJD_SetTrapDtLen(void *, s32);
void ADXSJD_SetDecPos(void *, s32); void ADXERR_CallErrFunc1(const char *);
void adxt_trap_entry(ADXT adxt) {
    void *sjd = adxt->sjd;
    SJ sji = adxt->sji;
    s32 spos, sofst, epos;
    SJCK ck;

    spos = ADXSJD_GetLpStartPos(sjd);
    sofst = ADXSJD_GetLpStartOfst(sjd);
    epos = ADXSJD_GetLpEndPos(sjd);
    if (adxt->stm == 0 && adxt->lpflg == 0) {
        ADXSJD_SetTrapNumSmpl(adxt->sjd, -1);
        return;
    }
    sji->vtbl->GetChunk(sji, 1, adxt->lp_skiplen, &ck);
    if (ck.len < adxt->lp_skiplen) {
        ADXERR_CallErrFunc1("E8101201 adxt_trap_entry: not enough data");
    }
    sji->vtbl->PutChunk(sji, 0, &ck);
    ADXSJD_SetTrapCnt(sjd, 0);
    adxt->trpnsmpl = epos - spos;
    ADXSJD_SetTrapNumSmpl(sjd, adxt->trpnsmpl);
    ADXSJD_SetTrapDtLen(sjd, sofst);
    ADXSJD_SetDecPos(sjd, spos);
    if (adxt->pmode == 2) {
        sji->vtbl->Reset(sji);
        sji->vtbl->GetChunk(sji, 1, sofst, &ck);
        sji->vtbl->PutChunk(sji, 0, &ck);
    }
    adxt->lpcnt++;
}
