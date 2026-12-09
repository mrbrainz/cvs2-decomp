/* dtr/DTR_Init ee-gcc2.9-991111 -O2 */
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

extern const char D_003D93A8[];
extern const char D_003D93C0[];
s32 dtr_init_cnt;

void DTR_Init(void) {
    printf(D_003D93A8, dtr_init_cnt);
    if (dtr_init_cnt == 0) {
        memset(dtr_obj, 0, sizeof(dtr_obj));
    }
    dtr_init_cnt++;
    printf(D_003D93C0);
}
