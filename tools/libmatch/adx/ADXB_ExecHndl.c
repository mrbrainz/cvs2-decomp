/* adxb_2EBC28/ADXB_ExecHndl ee-gcc2.9-991111 -O2 -G0 */
typedef short s16;
typedef struct {
    char pad00[0xA8];
    s16 format;
} ADXB_OBJ;
void ADXB_ExecOneAdx(ADXB_OBJ *adxb);
void ADXB_ExecOneAhx(ADXB_OBJ *adxb);
void ADXB_ExecOneSpsd(ADXB_OBJ *adxb);
void ADXB_ExecOneAiff(ADXB_OBJ *adxb);
void ADXB_ExecOneAu(ADXB_OBJ *adxb);
void ADXB_ExecOneWav(ADXB_OBJ *adxb);

void ADXB_ExecHndl(ADXB_OBJ *adxb) {
    if (adxb->format == 0) {
        ADXB_ExecOneAdx(adxb);
    } else if (adxb->format == 10) {
        ADXB_ExecOneAhx(adxb);
    } else if (adxb->format == 2) {
        ADXB_ExecOneSpsd(adxb);
    } else if (adxb->format == 3) {
        ADXB_ExecOneAiff(adxb);
    } else if (adxb->format == 4) {
        ADXB_ExecOneAu(adxb);
    } else if (adxb->format == 1) {
        ADXB_ExecOneWav(adxb);
    }
}
