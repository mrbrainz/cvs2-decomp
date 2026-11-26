typedef int Sint32;

typedef struct {
    Sint32 unk0;
    void *adxb;
} ADXSJD_OBJ;
typedef ADXSJD_OBJ *ADXSJD;

Sint32 ADXB_GetLpEndPos(void *adxb);

Sint32 ADXSJD_GetLpEndPos(ADXSJD sjd) {
    return ADXB_GetLpEndPos(sjd->adxb);
}
