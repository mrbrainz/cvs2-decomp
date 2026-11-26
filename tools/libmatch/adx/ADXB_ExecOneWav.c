/* adxb_2ECBA0/ADXB_ExecOneWav — ee-gcc2.9-991111 -O2 -G0 */
typedef short s16;

typedef struct {
    char pad[0xAA];
    s16 bps;
} ADXB_OBJ;

void ADXB_ExecOneWav4(ADXB_OBJ *adxb);
void ADXB_ExecOneWav8(ADXB_OBJ *adxb);
void ADXB_ExecOneWav16(ADXB_OBJ *adxb);

void ADXB_ExecOneWav(ADXB_OBJ *adxb) {
    if (adxb->bps == 2) {
        ADXB_ExecOneWav4(adxb);
    } else if (adxb->bps == 1) {
        ADXB_ExecOneWav8(adxb);
    } else if (adxb->bps == 0) {
        ADXB_ExecOneWav16(adxb);
    }
}
