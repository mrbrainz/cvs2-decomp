/* adxt_2F5220/adxt_stat_playing ee-gcc2.9-991111 -O2 */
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

s32 ADXSJD_GetStat(void *); s32 ADXSJD_GetNumChan(void *); void ADXRNA_SetTransSw(void *, s32);
s32 adxt_dbg_nch; s32 adxt_dbg_ndt;
void adxt_stat_playing(ADXT adxt) {
    s32 i, nch, ndt;

    if (ADXSJD_GetStat(adxt->sjd) == 3) {
        nch = ADXSJD_GetNumChan(adxt->sjd);
        adxt_dbg_nch = nch;
        for (i = 0; i < nch; i++) {
            ndt = adxt->sjo[i]->vtbl->GetNumData(adxt->sjo[i], 1);
            adxt_dbg_ndt = ndt;
            if (ndt >= 64) {
                break;
            }
        }
        if (i == nch) {
            ADXRNA_SetTransSw(adxt->rna, 0);
            adxt->stat = 4;
        }
    }
}
