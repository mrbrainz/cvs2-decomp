/* adxt_2F5220/ADXT_ExecErrChk ee-gcc2.9-991111 -O2 */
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

s32 ADXSJD_GetStat(void *); s32 ADXSJD_GetDecNumSmpl(void *); s32 ADXSTM_GetStat(void *);
void ADXT_Stop(ADXT); void adxt_RcvrReplay(ADXT);
void ADXT_ExecErrChk(ADXT adxt) {
    s32 stat = adxt->stat;
    s32 n, ndt;

    if (stat == 3 && adxt->pause_flag == 0 && ADXSJD_GetStat(adxt->sjd) != 3) {
        n = ADXSJD_GetDecNumSmpl(adxt->sjd);
        if (adxt->decnsmpl == n) {
            adxt->ecnt_dec++;
            if (adxt->ecnt_dec > adxt->svrfreq * 5) {
                adxt->errcode = -2;
            }
        } else {
            adxt->ecnt_dec = 0;
        }
        adxt->decnsmpl = n;
        if (adxt->errcode != 0) {
            if (adxt->autorcvr == 1 || adxt->autorcvr == 2) {
                ADXT_Stop(adxt);
            }
            if (adxt->autorcvr != 0) {
                adxt->errcode = 0;
                adxt->ecnt_dec = 0;
            }
        }
    } else {
        adxt->ecnt_dec = 0;
    }
    if ((stat == 1 || stat == 2 || stat == 3) && adxt->pause_flag == 0 && ADXSJD_GetStat(adxt->sjd) != 3) {
        if (adxt->sji != 0) {
            ndt = adxt->sji->vtbl->GetNumData(adxt->sji, 1);
        } else {
            ndt = 0;
        }
        if (ndt < 64) {
            adxt->ecnt_ibuf++;
            if (stat == 3) {
                if (adxt->ecnt_ibuf > adxt->svrfreq * 5) {
                    adxt->errcode = -1;
                }
            } else {
                if (adxt->ecnt_ibuf > adxt->svrfreq * 20) {
                    adxt->errcode = -1;
                }
            }
            if (adxt->errcode != 0) {
                if (adxt->autorcvr == 1) {
                    ADXT_Stop(adxt);
                } else if (adxt->autorcvr == 2) {
                    adxt_RcvrReplay(adxt);
                }
                if (adxt->autorcvr != 0) {
                    adxt->errcode = 0;
                    adxt->ecnt_ibuf = 0;
                }
            }
        } else {
            adxt->ecnt_ibuf = 0;
        }
    } else {
        adxt->ecnt_ibuf = 0;
    }
    if (adxt->stm != 0 && ADXSTM_GetStat(adxt->stm) == 4) {
        if (adxt->autorcvr == 1) {
            ADXT_Stop(adxt);
        } else if (adxt->autorcvr == 2) {
            adxt_RcvrReplay(adxt);
        }
        if (adxt->autorcvr != 0) {
            adxt->errcode = 0;
            adxt->ecnt_ibuf = 0;
        }
    }
}
