/* adxt_2F5220/adxt_set_outpan ee-gcc2.9-991111 -O2 */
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

s32 ADXSJD_GetNumChan(void *); void ADXRNA_SetOutPan(void *, s32, s32);
void adxt_set_outpan(ADXT adxt) {
    if (ADXSJD_GetNumChan(adxt->sjd) == 1) {
        if (adxt->outpan[0] == -128) {
            ADXRNA_SetOutPan(adxt->rna, 0, 0);
        } else {
            ADXRNA_SetOutPan(adxt->rna, 0, adxt->outpan[0]);
        }
    } else {
        if (adxt->outpan[0] == -128) {
            ADXRNA_SetOutPan(adxt->rna, 0, -15);
        } else {
            ADXRNA_SetOutPan(adxt->rna, 0, adxt->outpan[0]);
        }
        if (adxt->outpan[1] == -128) {
            ADXRNA_SetOutPan(adxt->rna, 1, 15);
        } else {
            ADXRNA_SetOutPan(adxt->rna, 1, adxt->outpan[1]);
        }
    }
}
