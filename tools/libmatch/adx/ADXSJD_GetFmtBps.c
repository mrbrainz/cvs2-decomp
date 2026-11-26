typedef int Sint32;

typedef struct {
    Sint32 unk0;
    void *adxb;
} ADXSJD_OBJ;
typedef ADXSJD_OBJ *ADXSJD;

Sint32 ADXB_GetFmtBps(void *adxb);

Sint32 ADXSJD_GetFmtBps(ADXSJD sjd) {
    return ADXB_GetFmtBps(sjd->adxb);
}
