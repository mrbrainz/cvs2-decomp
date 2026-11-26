typedef signed char Sint8;

typedef struct {
    Sint8 used;
    Sint8 stat;
} ADXSJD_OBJ;
typedef ADXSJD_OBJ *ADXSJD;

void adxsjd_decode_prep(ADXSJD sjd);
void adxsjd_decode_exec(ADXSJD sjd);

void ADXSJD_ExecHndl(ADXSJD sjd) {
    if (sjd->stat == 2) {
        adxsjd_decode_exec(sjd);
    } else if (sjd->stat == 1) {
        adxsjd_decode_prep(sjd);
    }
}
