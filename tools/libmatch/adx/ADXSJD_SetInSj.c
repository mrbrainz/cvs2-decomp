typedef int Sint32;

typedef struct {
    Sint32 unk0;
    void *adxb;
    void *insj;
} ADXSJD_OBJ;
typedef ADXSJD_OBJ *ADXSJD;

void ADXB_SetAhxInSj(void *adxb, void *sj);

void ADXSJD_SetInSj(ADXSJD sjd, void *sj) {
    sjd->insj = sj;
    ADXB_SetAhxInSj(sjd->adxb, sj);
}
