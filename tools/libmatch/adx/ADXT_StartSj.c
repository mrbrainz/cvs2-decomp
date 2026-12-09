/* adxt_2F36B0/ADXT_StartSj ee-gcc2.9-991111 -O2 */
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

void ADXT_Stop(ADXT); void ADXCRS_Lock(void); void ADXCRS_Unlock(void); void ADXSJD_SetInSj(void *, SJ); void ADXSJD_Start(void *);
s32 adxt_vsync_cnt;
void ADXT_StartSj(ADXT adxt, SJ sj) {
    s32 i;
    ADXT_Stop(adxt);
    ADXCRS_Lock();
    for (i = 0; i < adxt->maxnch; i++) adxt->sjo[i]->vtbl->Reset(adxt->sjo[i]);
    ADXSJD_SetInSj(adxt->sjd, sj);
    adxt->sji = sj;
    ADXSJD_Start(adxt->sjd);
    adxt->stat = 1;
    adxt->pmode = 3;
    adxt->lnk98 = 1;
    adxt->trpnsmpl = 0;
    adxt->tvofst = 0;
    adxt->svcnt = adxt_vsync_cnt;
    ADXCRS_Unlock();
}
