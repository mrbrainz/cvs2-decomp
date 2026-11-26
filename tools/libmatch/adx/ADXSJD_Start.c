typedef signed char s8;

typedef struct {
    s8 used;
    s8 stat;
} ADXSJD_OBJ;

void adxsjd_clear(ADXSJD_OBJ *sjd);

void ADXSJD_Start(ADXSJD_OBJ *sjd) {
    adxsjd_clear(sjd);
    sjd->stat = 1;
}
