/* adxsjd/adxsjd_decode_prep ee-gcc2.9-991111 -O2 -G0 */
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

void adxsjd_decode_prep(ADXSJD sjd)
{
    SJ sj = sjd->insj;
    ADXB adxb = sjd->adxb;
    SJCK ck, ck2;
    Sint32 hdrlen;

    sj->vtbl->GetChunk(sj, 1, 0x1000, &ck);
    if (ck.len < 0x10) {
        sj->vtbl->UngetChunk(sj, 1, &ck);
        return;
    }
    hdrlen = ADXB_DecodeHeader(adxb, ck.data, ck.len);
    if (hdrlen == 0 || ck.len < hdrlen) {
        sj->vtbl->UngetChunk(sj, 1, &ck);
        return;
    }
    sjd->hdrlen = hdrlen;
    if (ADXB_GetFormat(adxb) == 4)
        sjd->unk03 = 1;
    if (ADXB_GetFormat(adxb) == 2)
        memcpy(sjd->spsdinfo, ck.data, (ck.len > 0x40) ? 0x40 : ck.len);
    if (ADXB_GetFormat(adxb) == 10) {
        sj->vtbl->UngetChunk(sj, 1, &ck);
    } else {
        SJ_SplitChunk(&ck, hdrlen, &ck, &ck2);
        sj->vtbl->PutChunk(sj, 0, &ck);
        sj->vtbl->UngetChunk(sj, 1, &ck2);
    }
    sjd->stat = 2;
}
