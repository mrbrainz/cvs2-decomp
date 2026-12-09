/* adxt_2F36B0/ADXT_Create ee-gcc2.9-991111 -O2 */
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

void *memset(void *, int, u32); SJ SJRBF_Create(void *, s32, s32); void *ADXSJD_Create(SJ, s32, SJ *); void *ADXRNA_Create(SJ *, s32);
void *LSC_Create(SJ); void ADXT_Destroy(ADXT);
#define OBUF_SIZE 0x2000
#define OBUF_DIST (OBUF_SIZE + 0x60)
#define OBUF_BYTES (OBUF_DIST * sizeof(s16))
extern ADXT_OBJ adxt_obj[8];

ADXT ADXT_Create(s32 maxnch, char *work, s32 worksize) {
    ADXT adxt;
    char *wk;
    s32 size;
    s32 i;
    s32 no;

    wk = (char *)((u32)(work + 0x3F) & 0xFFFFFFC0);
    size = worksize - (wk - work);
    for (no = 0; no < 8; no++) {
        if (adxt_obj[no].used == 0) {
            break;
        }
    }
    if (no == 8) {
        return 0;
    }
    adxt = &adxt_obj[no];
    memset(adxt, 0, sizeof(ADXT_OBJ));
    adxt->obufsize = OBUF_SIZE;
    adxt->ibufxlen = 0x24;
    adxt->obufdist = OBUF_DIST;
    adxt->obuf = (s16 *)wk;
    adxt->maxnch = maxnch;
    adxt->ibuf = wk + maxnch * OBUF_BYTES;
    adxt->ibuflen = (size - maxnch * OBUF_BYTES - adxt->ibufxlen) / 0x800 * 0x800;
    adxt->sji = 0;
    adxt->sjf = SJRBF_Create(adxt->ibuf, adxt->ibuflen, adxt->ibufxlen);
    if (adxt->sjf == 0) {
        ADXT_Destroy(adxt);
        return 0;
    }
    for (i = 0; i < maxnch; i++) {
        adxt->sjo[i] = SJRBF_Create(adxt->obuf + adxt->obufdist * i, adxt->obufsize * sizeof(s16),
                                    (adxt->obufdist - adxt->obufsize) * sizeof(s16));
        if (adxt->sjo[i] == 0) {
            ADXT_Destroy(adxt);
            return 0;
        }
    }
    adxt->sjd = ADXSJD_Create(adxt->sjf, maxnch, adxt->sjo);
    if (adxt->sjd == 0) {
        ADXT_Destroy(adxt);
        return 0;
    }
    adxt->rna = ADXRNA_Create(adxt->sjo, maxnch);
    if (adxt->rna == 0) {
        ADXT_Destroy(adxt);
        return 0;
    }
    adxt->lsc = LSC_Create(adxt->sjf);
    if (adxt->lsc == 0) {
        ADXT_Destroy(adxt);
        return 0;
    }
    adxt->svrfreq = 60;
    adxt->maxsct = adxt->ibuflen / 2048;
    adxt->minsct = adxt->maxsct * 0.85;
    adxt->outvol = 0;
    for (i = 0; i < maxnch; i++) {
        adxt->outpan[i] = -128;
    }
    adxt->lpflg = 1;
    adxt->x54 = 0;
    adxt->x58 = 0;
    adxt->x5C = 0;
    adxt->errcode = 0;
    adxt->decnsmpl = 0;
    adxt->ecnt_dec = 0;
    adxt->ecnt_ibuf = 0;
    adxt->autorcvr = 1;
    adxt->pause_flag = 0;
    adxt->time_ofst = 0;
    adxt->lnkflg = 1;
    adxt->used = 1;
    return adxt;
}
