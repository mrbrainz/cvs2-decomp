typedef int Sint32;

typedef struct {
    char pad0[0x04];
    void *adxb;
    char pad8[0x30];
    Sint32 max_dec_smpl;
} ADXSJD_OBJ;
typedef ADXSJD_OBJ *ADXSJD;

void ADXB_SetAhxDecSmpl(void *adxb, Sint32 max_nsmpl);

void ADXSJD_SetMaxDecSmpl(ADXSJD sjd, Sint32 max_nsmpl) {
    sjd->max_dec_smpl = max_nsmpl;
    ADXB_SetAhxDecSmpl(sjd->adxb, max_nsmpl);
}
