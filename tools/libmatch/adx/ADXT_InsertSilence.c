/* adxt_2F36B0/ADXT_InsertSilence ee-gcc2.9-991111 -O2 */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { char *data; s32 len; } SJCK;
typedef struct SJ_OBJ *SJ;
typedef struct {
    void *fn[3];
    void (*Destroy)(SJ);
    void *fn10;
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
    char *ibuf; s32 ibuflen; s32 ibufxlen; s16 *obuf; s32 obufsize; s32 obufdist;
    s32 svrfreq;
    s16 maxsct; s16 minsct; s16 outvol; s16 outpan[2]; char pad46[2];
    s32 maxdecsmpl; s32 lpcnt; s32 lp_skiplen;
    s32 x54; s32 x58; s32 x5C;
    s16 errcode; char pad62[2]; s32 decnsmpl; s16 ecnt_dec; s16 ecnt_ibuf;
    s8 lpflg; s8 autorcvr; char pad6E[2]; s8 wpflag; s8 rdyflag; s8 pause_flag; char pad73;
    void *amp; SJ ampsji[2]; SJ ampsjo[2]; s32 time_ofst;
    s32 lesct; s32 trpnsmpl; void *lsc; s8 lnkflg; char pad99[3]; s32 tvofst; s32 svcnt;
} ADXT_OBJ;
typedef ADXT_OBJ *ADXT;

void *memset(void *, int, u32); void SJ_SplitChunk(SJCK *, s32, SJCK *, SJCK *);

s32 ADXT_InsertSilence(ADXT adxt, s32 nch, s32 nsmpl) {
    SJ sji = adxt->sji;
    SJCK ck, ck2;
    s32 blklen;
    s32 len;
    s32 n;
    s32 total;

    if (sji == 0) {
        return 0;
    }
    blklen = nch * 18;
    len = nsmpl / 32 * blklen;
    sji->vtbl->GetChunk(sji, 0, len, &ck);
    n = ck.len / blklen * blklen;
    memset(ck.data, 0, n);
    SJ_SplitChunk(&ck, n, &ck, &ck2);
    total = n;
    sji->vtbl->PutChunk(sji, 1, &ck);
    sji->vtbl->UngetChunk(sji, 0, &ck2);
    sji->vtbl->GetChunk(sji, 0, len - total, &ck);
    n = ck.len / blklen * blklen;
    memset(ck.data, 0, n);
    SJ_SplitChunk(&ck, n, &ck, &ck2);
    total += n;
    sji->vtbl->PutChunk(sji, 1, &ck);
    sji->vtbl->UngetChunk(sji, 0, &ck2);
    return total / blklen * 32;
}
