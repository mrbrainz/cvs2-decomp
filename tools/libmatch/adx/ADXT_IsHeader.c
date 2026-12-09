/* adxt_2F36B0/ADXT_IsHeader ee-gcc2.9-991111 -O2 -G0 */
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

s32 ADX_DecodeInfo(void *, s32, s16 *, s8 *, s8 *, s8 *, s8 *, s32 *, s32 *, s32 *);
s32 ADXT_IsHeader(u16 *adr, s32 siz, s32 *hdrlen) {
    s16 dlen; s8 code, bps, blksiz, nch; s32 sfreq, nsmpl, nsmpl_blk;
    if (siz < 2) return 0;
    if ((u16)((*adr >> 8) | (*adr << 8)) != 0x8000) return 0;
    if (ADX_DecodeInfo(adr, siz, &dlen, &code, &bps, &blksiz, &nch, &sfreq, &nsmpl, &nsmpl_blk) < 0) return 0;
    *hdrlen = dlen;
    return 1;
}
