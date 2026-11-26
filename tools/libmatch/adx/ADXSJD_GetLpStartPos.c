typedef int Sint32;

typedef struct {
    Sint32 unk0;
    void *adxb;
} ADXSJD_OBJ;
typedef ADXSJD_OBJ *ADXSJD;

Sint32 ADXB_GetLpStartPos(void *adxb);

Sint32 ADXSJD_GetLpStartPos(ADXSJD sjd) {
    return ADXB_GetLpStartPos(sjd->adxb);
}
