/* dtr/DTR_ExecHndl ee-gcc2.9-991111 -O2 -G0 */
typedef signed char s8;
typedef int s32;
typedef unsigned int u32;
typedef struct {
    char *data;
    s32 len;
} SJCK;
typedef struct sj_obj *SJ;
typedef struct {
    void (*QueryInterface)(void);
    void (*AddRef)(void);
    void (*Release)(void);
    void (*Destroy)(void);
    void (*GetUuid)(void);
    void (*Reset)(void);
    void (*GetChunk)(SJ sj, s32 id, s32 nbyte, SJCK *ck);
    void (*UngetChunk)(SJ sj, s32 id, SJCK *ck);
    void (*PutChunk)(SJ sj, s32 id, SJCK *ck);
} SJ_IF;
struct sj_obj {
    SJ_IF *vtbl;
};
typedef struct {
    u32 data;
    u32 addr;
    u32 size;
    u32 mode;
} sceSifDmaData;
typedef struct {
    s8 used;
    s8 stat;
    s8 phase;
    SJ sjin;
    SJ sjout;
    SJCK ckin;
    SJCK ckout;
    sceSifDmaData dma;
    u32 dmaid;
    s32 unk30;
    s32 unk34;
    s32 unit;
    s32 total;
} DTR_OBJ;
extern DTR_OBJ dtr_obj[16];
int printf(const char *, ...);
void *memset(void *, int, u32);
void SJCRS_Lock(void);
void SJCRS_Unlock(void);

void SJ_SplitChunk(SJCK *ck, s32 nbyte, SJCK *ck1, SJCK *ck2);
int sceSifDmaStat(u32);
u32 sceSifSetDma(sceSifDmaData *, int);
void SyncDCache(void *, void *);
extern const char D_003D92B8[];
extern const char D_003D92D8[];
extern const char D_003D9300[];
extern const char D_003D9330[];
extern const char D_003D9358[];
extern const char D_003D9380[];

void DTR_ExecHndl(DTR_OBJ *dtr) {
    SJCK cki;
    SJCK cki2;
    SJCK cko;
    SJCK cko2;
    s32 len;

    if (dtr->stat != 1) {
        return;
    }
    if (dtr->phase == 1 && sceSifDmaStat(dtr->dmaid) < 0) {
        dtr->sjin->vtbl->PutChunk(dtr->sjin, 0, &dtr->ckin);
        dtr->ckin.data = 0;
        dtr->ckin.len = 0;
        dtr->sjout->vtbl->PutChunk(dtr->sjout, 1, &dtr->ckout);
        dtr->ckout.data = 0;
        dtr->ckout.len = 0;
        dtr->total += dtr->ckin.len;
        dtr->phase = 0;
        if (dtr->ckin.len != 0) {
            printf(D_003D92B8);
            while (1);
        }
    }
    if (dtr->phase == 0) {
        dtr->sjin->vtbl->GetChunk(dtr->sjin, 1, 0x7FFFFFFF, &cki);
        dtr->sjout->vtbl->GetChunk(dtr->sjout, 0, 0x7FFFFFFF, &cko);
        len = (cki.len < cko.len) ? cki.len : cko.len;
        len = len / dtr->unit * dtr->unit;
        SJ_SplitChunk(&cki, len, &cki, &cki2);
        dtr->sjin->vtbl->UngetChunk(dtr->sjin, 1, &cki2);
        SJ_SplitChunk(&cko, len, &cko, &cko2);
        dtr->sjout->vtbl->UngetChunk(dtr->sjout, 0, &cko2);
        if (len > 0) {
            if (cki.len & 0x3F) {
                printf(D_003D92D8);
                printf(D_003D9300, cki.data, cko.data, cki.len);
                while (1);
            }
            if ((u32)cki.data & 0x3F) {
                printf(D_003D9330);
                printf(D_003D9300, cki.data, cko.data, cki.len);
                while (1);
            }
            if ((u32)cko.data & 0x3F) {
                printf(D_003D9358);
                printf(D_003D9300, cki.data, cko.data, cki.len);
                while (1);
            }
            SyncDCache(cki.data, cki.data + (cki.len - 1));
            dtr->dma.data = (u32)cki.data & 0x0FFFFFFF;
            dtr->dma.addr = (u32)cko.data;
            dtr->dma.size = cki.len;
            dtr->dma.mode = 0;
            dtr->dmaid = sceSifSetDma(&dtr->dma, 1);
            if (dtr->dmaid == 0) {
                printf(D_003D9380);
                dtr->sjin->vtbl->UngetChunk(dtr->sjin, 1, &cki);
                dtr->sjout->vtbl->UngetChunk(dtr->sjout, 0, &cko);
                return;
            }
            dtr->ckin = cki;
            dtr->ckout = cko;
            dtr->phase = 1;
        }
    }
}
