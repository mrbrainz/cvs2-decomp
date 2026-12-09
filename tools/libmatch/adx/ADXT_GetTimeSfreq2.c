/* adxt_2F36B0/ADXT_GetTimeSfreq2 ee-gcc2.9-991111 -O2 -G0 */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32;
typedef struct SJ_OBJ *SJ;
typedef struct { void *fn[5]; void (*Reset)(SJ); void *fn18[3]; s32 (*GetNumData)(SJ, s32); } SJ_IF;
struct SJ_OBJ { SJ_IF *vtbl; };
typedef struct {
    s8 used; s8 stat; s8 pmode; s8 maxnch;
    void *sjd; void *stm; void *rna; SJ sjf; SJ sji; SJ sjo[2];
    char pad20[0x1C];
    s16 maxsct; s16 minsct; s16 outvol; s16 outpan[2];
    char pad46[6]; s32 trpnsmpl;
    char pad50[0x22]; s8 pause_flag; char pad73[0x15];
    s32 time_ofst; char pad8C[0xC]; s8 lnk98; char pad99[3]; s32 tvofst; s32 svcnt;
} ADXT_OBJ;
typedef ADXT_OBJ *ADXT;

s32 ADXRNA_GetNumData(void *); s32 ADXSJD_GetDecNumSmpl(void *); s32 ADXSJD_GetOutBps(void *); s32 ADXSJD_GetSfreq(void *); s32 ADXSJD_GetTotalNumSmpl(void *);
void ADXRNA_GetTime(void *, s32 *, s32 *);
void ADXT_GetTimeSfreq2(ADXT adxt, s32 *ncount, s32 *tscale) {
    s32 dec;
    if (adxt->stat == 3 || adxt->stat == 4) {
        *tscale = ADXSJD_GetSfreq(adxt->sjd);
        dec = ADXSJD_GetDecNumSmpl(adxt->sjd);
        *ncount = dec - ADXRNA_GetNumData(adxt->rna);
    } else if (adxt->stat == 5) {
        *ncount = ADXSJD_GetTotalNumSmpl(adxt->sjd);
        *tscale = ADXSJD_GetSfreq(adxt->sjd);
        *ncount *= 16 / ADXSJD_GetOutBps(adxt->sjd);
    } else {
        *ncount = 0;
        *tscale = 1;
    }
    *ncount += adxt->time_ofst;
}
