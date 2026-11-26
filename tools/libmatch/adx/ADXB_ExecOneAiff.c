typedef short Sint16;

typedef struct {
    char pad[0xAA];
    Sint16 fmt_bps_byte;
} ADXB_OBJ;
typedef ADXB_OBJ *ADXB;

void ADXB_ExecOneAiff8(ADXB adxb);
void ADXB_ExecOneAiff16(ADXB adxb);

void ADXB_ExecOneAiff(ADXB adxb) {
    if (adxb->fmt_bps_byte == 1) {
        ADXB_ExecOneAiff8(adxb);
    } else {
        ADXB_ExecOneAiff16(adxb);
    }
}
