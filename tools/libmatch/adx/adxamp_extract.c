/* adxamp/adxamp_extract ee-gcc2.9-991111 -O2 */
typedef signed char s8;
typedef short s16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef struct {
    void *data;
    s32 len;
} SJCK;
typedef struct SJ_OBJ SJ_OBJ;
typedef struct {
    void *fn00[6];
    void (*GetChunk)(SJ_OBJ *sj, s32 id, s32 nbyte, SJCK *ck);
    void (*UngetChunk)(SJ_OBJ *sj, s32 id, SJCK *ck);
    void (*PutChunk)(SJ_OBJ *sj, s32 id, SJCK *ck);
    s32 (*GetNumData)(SJ_OBJ *sj, s32 id);
} SJ_VTBL;
struct SJ_OBJ {
    const SJ_VTBL *vtbl;
};
typedef struct {
    s8 used;
    s8 stat;
    s8 x02;
    SJ_OBJ *sji[2];
    SJ_OBJ *sjo[2];
    s32 wpos[2];
    s32 nch;
    s32 sfreq;
    f32 frmlen;
    f32 frmprd;
    s32 nframe;
} ADXAMP_OBJ;
extern ADXAMP_OBJ adxamp_obj[8];
void ADXCRS_Lock(void);
void ADXCRS_Unlock(void);

typedef struct {
    s32 amp;
    s32 pos;
    s32 sfreq;
    s32 nsmpl;
} ADXAMP_FRM;

void adxamp_extract(ADXAMP_OBJ *amp) {
    SJCK ck;
    SJCK cko;
    ADXAMP_FRM *frm;
    s16 *p;
    s32 nsmpl;
    s32 nfrm;
    s32 nroom;
    s32 ch, i, j;
    s32 cnt, n, max, val;

    nsmpl = amp->sfreq * amp->frmlen;
    for (ch = 0; ch < amp->nch; ch++) {
        nfrm = amp->sji[ch]->vtbl->GetNumData(amp->sji[ch], 1) / sizeof(s16);
        nfrm /= nsmpl;
        nroom = amp->sjo[ch]->vtbl->GetNumData(amp->sjo[ch], 0) / sizeof(ADXAMP_FRM);
        if (nfrm < nroom) {
            nroom = nfrm;
        }
        for (i = 0; i < nroom; i++) {
            max = 0;
            for (cnt = 0; cnt < nsmpl; cnt += n) {
                amp->sji[ch]->vtbl->GetChunk(amp->sji[ch], 1, (nsmpl - cnt) * 2, &ck);
                n = ck.len / sizeof(s16);
                p = ck.data;
                for (j = 0; j < n; j++) {
                    val = *p++;
                    if (val < 0) {
                        val = -val;
                    }
                    if (max < val) {
                        max = val;
                    }
                }
                amp->sji[ch]->vtbl->PutChunk(amp->sji[ch], 0, &ck);
            }
            amp->sjo[ch]->vtbl->GetChunk(amp->sjo[ch], 0, sizeof(ADXAMP_FRM), &cko);
            if (cko.len == 0) {
                while (1) {
                }
            }
            frm = cko.data;
            frm->amp = max;
            frm->pos = amp->wpos[ch];
            frm->sfreq = amp->sfreq;
            frm->nsmpl = nsmpl;
            amp->sjo[ch]->vtbl->PutChunk(amp->sjo[ch], 1, &cko);
            amp->wpos[ch] += nsmpl;
            amp->nframe++;
        }
    }
}
