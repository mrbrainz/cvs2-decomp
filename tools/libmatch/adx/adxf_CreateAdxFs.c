typedef struct {
    signed char f_0;
    signed char f_1;
    signed char f_2;
    signed char f_3;
    int f_4;
    int f_8;
    char padC[0xC];
    int f_18;
    int f_1c;
    int f_20;
    char pad24[8];
    int f_2c;
} ADXF_OBJ;
ADXF_OBJ *adxf_AllocAdxFs(void);
ADXF_OBJ *adxf_CreateAdxFs(void) {
    ADXF_OBJ *adxf = adxf_AllocAdxFs();
    if (adxf == 0) {
        return 0;
    }
    adxf->f_1 = 1;
    adxf->f_2c = 0x200;
    adxf->f_0 = 1;
    adxf->f_4 = 0;
    adxf->f_18 = 0;
    adxf->f_1c = 0;
    adxf->f_20 = 0;
    adxf->f_2 = 0;
    adxf->f_8 = 0;
    return adxf;
}
