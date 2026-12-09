/* dtr/DTR_Create ee-gcc2.9-991111 -O2 -G0 */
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


DTR_OBJ *DTR_Create(SJ sjin, SJ sjout) {
    DTR_OBJ *dtr;
    s32 i;

    SJCRS_Lock();
    for (i = 0; i < 16; i++) {
        dtr = &dtr_obj[i];
        if (dtr->used == 0) {
            break;
        }
    }
    if (i == 16) {
        dtr = 0;
    } else {
        memset(dtr, 0, sizeof(DTR_OBJ));
        dtr->unit = 64;
        dtr->sjin = sjin;
        dtr->sjout = sjout;
        dtr->stat = 0;
        dtr->phase = 0;
        dtr->unk30 = 1;
        dtr->unk34 = 0;
        dtr->used = 1;
    }
    SJCRS_Unlock();
    return dtr;
}
