typedef signed char s8;
typedef int s32;

typedef struct {
    void *data;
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
    void (*GetChunk)(void);
    void (*UngetChunk)(SJ sj, s32 id, SJCK *ck);
} SJ_IF;

struct sj_obj {
    SJ_IF *vtbl;
};

typedef struct {
    s8 used;
    s8 stat;
    SJ sjin;
    SJ sjout;
    SJCK ckin;
    SJCK ckout;
} DTR_OBJ;

void DTR_Stop(DTR_OBJ *dtr) {
    dtr->stat = 0;
    if (dtr->ckin.data != 0) {
        dtr->sjin->vtbl->UngetChunk(dtr->sjin, 1, &dtr->ckin);
        dtr->ckin.data = 0;
        dtr->ckin.len = 0;
    }
    if (dtr->ckout.data != 0) {
        dtr->sjout->vtbl->UngetChunk(dtr->sjout, 0, &dtr->ckout);
        dtr->ckout.data = 0;
        dtr->ckout.len = 0;
    }
}
