typedef struct {
    signed char used;
    char pad[0x137];
} ADXF_OBJ;

extern ADXF_OBJ adxf_obj[16];

ADXF_OBJ *adxf_AllocAdxFs(void) {
    int i;
    ADXF_OBJ *adxf;

    adxf = 0;
    for (i = 0; i < 16; i++) {
        if (adxf_obj[i].used == 0) {
            adxf = &adxf_obj[i];
            break;
        }
    }
    return adxf;
}
