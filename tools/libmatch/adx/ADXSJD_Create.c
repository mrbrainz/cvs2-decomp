/* adxsjd/ADXSJD_Create ee-gcc2.9-991111 -O2 -G0 */
typedef signed char Sint8;
typedef short Sint16;
typedef unsigned short Uint16;
typedef int Sint32;
typedef unsigned int Uint32;
typedef struct {
    Sint8 *data;
    Sint32 len;
} SJCK;
typedef struct SJ_OBJ SJ_OBJ;
typedef SJ_OBJ *SJ;
typedef struct {
    void *unk00[6];
    void (*GetChunk)(SJ sj, Sint32 id, Sint32 nbyte, SJCK *ck);
    void (*UngetChunk)(SJ sj, Sint32 id, SJCK *ck);
    void (*PutChunk)(SJ sj, Sint32 id, SJCK *ck);
    Sint32 (*GetNumData)(SJ sj, Sint32 id);
} SJ_IF;
struct SJ_OBJ {
    SJ_IF *vtbl;
};
typedef struct ADXB_OBJ *ADXB;
typedef struct {
    Sint8 used;
    Sint8 stat;
    Sint8 maxnch;
    Sint8 unk03;
    ADXB adxb;
    SJ insj;
    SJ outsj[2];
    SJCK inck;
    SJCK outck[2];
    Sint32 decpos;
    Sint32 decdtlen;
    Sint32 decnsmpl;
    Sint32 maxdecsmpl;
    Sint32 trapnsmpl;
    Sint32 trapcnt;
    Sint32 trapdtlen;
    void (*trapfunc)(void *obj);
    void *trapobj;
    void (*fltfunc)(void *obj, Sint32 ch, Sint8 *data, Sint32 len);
    void *fltobj;
    Sint8 spsdinfo[0x40];
    Sint32 hdrlen;
} ADXSJD_OBJ;
typedef ADXSJD_OBJ *ADXSJD;

Sint32 ADXB_GetTotalNumSmpl(ADXB adxb);
Sint32 ADXB_GetDecDtLen(ADXB adxb);
Sint32 ADXB_GetDecNumSmpl(ADXB adxb);
Sint32 ADXB_GetNumChan(ADXB adxb);
Sint32 ADXB_GetFormat(ADXB adxb);
Sint16 *ADXB_GetPcmBuf(ADXB adxb);
Sint32 ADXB_DecodeHeader(ADXB adxb, Sint8 *data, Sint32 len);
void ADXB_EntryData(ADXB adxb, Sint8 *data, Sint32 len);
void ADXB_Start(ADXB adxb);
void ADXB_Reset(ADXB adxb);
Sint8 *SJRBF_GetBufPtr(SJ sj);
Sint32 SJRBF_GetBufSize(SJ sj);
Sint32 SJRBF_GetXtrSize(SJ sj);
void SJ_SplitChunk(SJCK *ck, Sint32 nbyte, SJCK *ck1, SJCK *ck2);
void *memcpy(void *dst, const void *src, Uint32 n);

extern ADXSJD_OBJ adxsjd_obj[8];
Sint16 *adxsjd_get_wr(void *obj, Sint32 *wpos, Sint32 *nroom, Sint32 *lpos);
void adxsjd_clear(ADXSJD sjd);
ADXB ADXB_Create(Sint32 maxnch, Sint8 *buf, Sint32 size, Sint32 dist);
void ADXB_EntryGetWrFunc(ADXB adxb, Sint16 *(*func)(void *, Sint32 *, Sint32 *, Sint32 *), void *obj);
ADXSJD ADXSJD_Create(SJ insj, Sint32 maxnch, SJ *outsj)
{
    ADXSJD sjd;
    SJ sj = outsj[0];
    Sint32 i;
    Sint8 *buf;
    Sint32 size, xsize;

    for (i = 0; i < 8; i++) {
        if (adxsjd_obj[i].used == 0)
            break;
    }
    if (i == 8)
        return 0;
    sjd = &adxsjd_obj[i];
    buf = SJRBF_GetBufPtr(sj);
    size = SJRBF_GetBufSize(sj) / sizeof(Sint16);
    xsize = SJRBF_GetXtrSize(sj) / sizeof(Sint16);
    sjd->adxb = ADXB_Create(maxnch, buf, size, size + xsize);
    ADXB_EntryGetWrFunc(sjd->adxb, adxsjd_get_wr, sjd);
    if (sjd->adxb == 0)
        return 0;
    sjd->insj = insj;
    sjd->maxnch = maxnch;
    for (i = 0; i < maxnch; i++)
        sjd->outsj[i] = outsj[i];
    sjd->stat = 0;
    adxsjd_clear(sjd);
    sjd->trapfunc = 0;
    sjd->trapobj = 0;
    sjd->fltfunc = 0;
    sjd->fltobj = 0;
    sjd->used = 1;
    return sjd;
}
