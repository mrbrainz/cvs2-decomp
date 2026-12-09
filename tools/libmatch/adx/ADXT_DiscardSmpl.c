/* adxt_2F36B0/ADXT_DiscardSmpl ee-gcc2.9-991111-01 -O2 -Wa,-mips4 */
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

s32 ADXRNA_DiscardData(void *, s32); void ADXT_ExecServer(void); void ADXRNA_GetTime(void *, s32 *, s32 *);
s32 adxt_time_unit; s32 adxt_vsync_cnt;
s32 ADXT_DiscardSmpl(ADXT adxt, s32 nsmpl) {
    s32 ncount, tscale, n;
    if (adxt->pause_flag == 0) return 0;
    n = ADXRNA_DiscardData(adxt->rna, nsmpl);
    ADXT_ExecServer();
    ADXRNA_GetTime(adxt->rna, &ncount, &tscale);
    adxt->svcnt = adxt_vsync_cnt;
    adxt->tvofst = (float)ncount / (float)tscale * (float)adxt_time_unit;
    return n;
}
