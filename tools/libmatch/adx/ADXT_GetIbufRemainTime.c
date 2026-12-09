/* adxt_2F36B0/ADXT_GetIbufRemainTime ee-gcc2.9-991111-01 -O2 -G0 */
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

s32 ADXT_GetStat(ADXT); s32 ADXT_GetNumChan(ADXT); s32 ADXT_GetSfreq(ADXT);
float ADXT_GetIbufRemainTime(ADXT adxt) {
    float t = 0.0f;
    s32 ndata, nch;
    if (ADXT_GetStat(adxt) >= 2 && adxt->sji != 0) {
        ndata = adxt->sji->vtbl->GetNumData(adxt->sji, 1);
        nch = ADXT_GetNumChan(adxt);
        t = (float)(ndata / (nch * 18) * 32) / (float)ADXT_GetSfreq(adxt);
    }
    return t;
}
