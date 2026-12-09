/* adxamp/ADXAMP_Create ee-gcc2.9-991111 -O2 */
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

ADXAMP_OBJ *ADXAMP_Create(s32 nch, SJ_OBJ **sji, SJ_OBJ **sjo) {
    ADXAMP_OBJ *amp;
    s32 i, ch;

    for (i = 0; i < 8; i++) {
        if (adxamp_obj[i].used == 0) {
            break;
        }
    }
    if (i == 8) {
        return 0;
    }
    ADXCRS_Lock();
    amp = &adxamp_obj[i];
    amp->x02 = nch;
    for (ch = 0; ch < nch; ch++) {
        amp->sji[ch] = sji[ch];
        amp->sjo[ch] = sjo[ch];
        amp->wpos[ch] = 0;
    }
    amp->nch = nch;
    amp->sfreq = 44100;
    amp->stat = 0;
    amp->nframe = 0;
    amp->frmlen = 0.1f;
    amp->frmprd = 0.1f;
    amp->used = 1;
    ADXCRS_Unlock();
    return amp;
}
