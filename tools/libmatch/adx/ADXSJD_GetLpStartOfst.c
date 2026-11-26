typedef int Sint32;

typedef struct {
    Sint32 unk0;
    void *adxb;
} ADXSJD_OBJ;
typedef ADXSJD_OBJ *ADXSJD;

Sint32 ADXB_GetLpStartOfst(void *adxb);

Sint32 ADXSJD_GetLpStartOfst(ADXSJD sjd) {
    return ADXB_GetLpStartOfst(sjd->adxb);
}
