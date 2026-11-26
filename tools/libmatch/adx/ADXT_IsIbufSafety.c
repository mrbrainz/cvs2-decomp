typedef struct sj_obj *SJ;
typedef struct {
    void *pad[9];
    int (*GetNumData)(SJ sj, int id);
} SJ_VTBL;
struct sj_obj {
    SJ_VTBL *vtbl;
};

typedef struct {
    char pad0[0x14];
    SJ sjf;
    char pad18[0x26];
    short minsct;
} ADXT_OBJ;

int ADXT_IsIbufSafety(ADXT_OBJ *adxt) {
    SJ sj;
    int ndat;

    sj = adxt->sjf;
    if (sj != 0) {
        ndat = (*sj->vtbl->GetNumData)(sj, 1);
        return (ndat >= (adxt->minsct << 11));
    }
    return 0;
}
