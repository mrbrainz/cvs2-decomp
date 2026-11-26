typedef signed char s8;
typedef int s32;
typedef s32 M2C_UNK;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))
#define NULL 0

M2C_UNK ADXF_Ocbi(s32, s32);                        /* extern */
extern s32 adxf_ocbi_fg;

void adxf_CloseSjStm(void *arg0) {
    if ((M2C_FIELD(arg0, void ***, 8) != NULL) && (M2C_FIELD(arg0, s8 *, 2) == 0)) {
        if (adxf_ocbi_fg == 1) {
            ADXF_Ocbi(M2C_FIELD(arg0, s32 *, 0x24), M2C_FIELD(arg0, s32 *, 0x28));
        }
        M2C_FIELD(*M2C_FIELD(arg0, void ***, 8), M2C_UNK (**)(void **, void **), 0xC)(M2C_FIELD(arg0, void ***, 8), M2C_FIELD(arg0, void ***, 8));
        M2C_FIELD(arg0, void ***, 8) = NULL;
    }
}
