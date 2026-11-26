typedef struct {
    signed char used;
    char pad[0x137];
} ADXF_OBJ;

extern ADXF_OBJ adxf_obj[16];
void ADXF_Close(ADXF_OBJ *adxf);

void ADXF_CloseAll(void) {
    int i;
    ADXF_OBJ *adxf;

    for (i = 0; i < 16; i++) {
        adxf = &adxf_obj[i];
        if (adxf->used == 1) {
            ADXF_Close(adxf);
        }
    }
}
