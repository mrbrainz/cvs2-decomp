/* adxsjd/adxsjd_decexec_start ee-gcc2.9-991111 -O2 -G0 */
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

#define BSWAP_U16(x) ((Uint16)((((x) >> 8) & 0xFF) | (((x) << 8) & 0xFF00)))
Sint32 ADXSJD_GetTotalNumSmpl(ADXSJD sjd);
Sint32 ADXSJD_GetBlkSmpl(ADXSJD sjd);
void adxsjd_decexec_start(ADXSJD sjd)
{
    ADXB adxb = sjd->adxb;
    SJ sj = sjd->insj;
    Sint32 blksmpl, room;

    if (sjd->unk03 == 1 && sj->vtbl->GetNumData(sj, 1) == 0) {
        sjd->stat = 3;
    } else {
        sj->vtbl->GetChunk(sj, 1, 0x7FFFFFFF, &sjd->inck);
        if ((ADXB_GetFormat(adxb) == 0 && sjd->inck.len >= 2
             && BSWAP_U16(*(Uint16 *)sjd->inck.data) == 0x8001)
            || sjd->decnsmpl >= ADXSJD_GetTotalNumSmpl(sjd)) {
            sjd->stat = 3;
            sj->vtbl->UngetChunk(sj, 1, &sjd->inck);
        } else {
            blksmpl = ADXSJD_GetBlkSmpl(sjd);
            room = sjd->outsj[0]->vtbl->GetNumData(sjd->outsj[0], 0) / sizeof(Sint16);
            if (room < blksmpl) {
                sj->vtbl->UngetChunk(sj, 1, &sjd->inck);
            } else {
                if (ADXB_GetFormat(adxb) == 10)
                    sj->vtbl->UngetChunk(sj, 1, &sjd->inck);
                ADXB_EntryData(adxb, sjd->inck.data, sjd->inck.len);
                ADXB_Start(adxb);
            }
        }
    }
}
