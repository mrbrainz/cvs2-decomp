typedef struct LSC_OBJ LSC_OBJ;
typedef struct { void *f[5]; void (*stop)(void *); } SJ_IF;
typedef struct { SJ_IF *vtbl; } SJ_OBJ;
typedef struct { char p[2]; signed char stat; char q[0x11]; SJ_OBJ *sji; char r[0x7C]; LSC_OBJ *lsc; } ADXT_OBJ;
void ADXCRS_Lock(void); void ADXCRS_Unlock(void); void LSC_Stop(LSC_OBJ *); void ADXT_StopWithoutLsc(ADXT_OBJ *);
void ADXT_Stop(ADXT_OBJ *adxt) {
    ADXCRS_Lock();
    if (adxt->stat == 4) {
        LSC_Stop(adxt->lsc);
        if (adxt->sji != 0) adxt->sji->vtbl->stop(adxt->sji);
    }
    ADXT_StopWithoutLsc(adxt);
    ADXCRS_Unlock();
}
