typedef int Sint32;

typedef struct {
    Sint32 unk0;
    void *adxb;
} ADXSJD_OBJ;
typedef ADXSJD_OBJ *ADXSJD;

Sint32 ADXB_GetBlkLen(void *adxb);

Sint32 ADXSJD_GetBlkLen(ADXSJD sjd) {
    return ADXB_GetBlkLen(sjd->adxb);
}
