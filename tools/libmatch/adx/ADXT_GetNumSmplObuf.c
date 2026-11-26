/* adxt_2F36B0/ADXT_GetNumSmplObuf — ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;

typedef struct sj_obj *SJ;
typedef struct {
    char pad[0x24];
    s32 (*GetNumData)(SJ sj, s32 lin);
} SJ_VTBL;
struct sj_obj {
    SJ_VTBL *vtbl;
};

typedef struct {
    char pad[0x18];
    SJ sjo[2];
} ADXT_OBJ;

s32 ADXT_GetNumSmplObuf(ADXT_OBJ *adxt, s32 chno) {
    SJ sj;

    sj = adxt->sjo[chno];
    if (sj != 0) {
        return sj->vtbl->GetNumData(sj, 1) / 2;
    }
    return 0;
}
