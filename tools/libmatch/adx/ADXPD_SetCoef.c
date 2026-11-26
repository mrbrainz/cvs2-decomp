typedef struct {
    char pad[0x30];
    short coef0;
    short coef1;
} ADXPD_OBJ;

void ADX_GetCoefficient(int cof, int srate, short *k0, short *k1);

void ADXPD_SetCoef(ADXPD_OBJ *adxpd, int srate, int cof) {
    ADX_GetCoefficient(cof, srate, &adxpd->coef0, &adxpd->coef1);
}
