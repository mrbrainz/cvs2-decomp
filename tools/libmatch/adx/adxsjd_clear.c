typedef struct {
    char pad0[3];
    signed char f_3;
    char pad4[0x28];
    int f_2c;
    int f_30;
    int f_34;
    int f_38;
    int f_3c;
    int f_40;
    int f_44;
    char pad48[0x50];
    int f_98;
} ADXSJD_OBJ;
void adxsjd_clear(ADXSJD_OBJ *sjd) {
    sjd->f_3 = 0;
    sjd->f_98 = 0;
    sjd->f_2c = 0;
    sjd->f_30 = 0;
    sjd->f_34 = 0;
    sjd->f_40 = 0;
    sjd->f_44 = 0;
    sjd->f_38 = 0x7FFFFFFF;
    sjd->f_3c = -1;
}
