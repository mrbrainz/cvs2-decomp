/* adxt_2F36B0/ADXT_SetReloadTime ee-gcc2.9-991111 -O2 -G0 -Wa,-mips4 */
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

void ADXT_SetReloadTime(ADXT adxt, float time, s32 nch, s32 sfreq) {
    s32 nsct, nsmpl, frmlen;
    nsmpl = time * sfreq;
    frmlen = nch * 18;
    nsct = nsmpl / 32 * frmlen / 2048;
    adxt->minsct = nsct < adxt->maxsct ? nsct : adxt->maxsct;
}
