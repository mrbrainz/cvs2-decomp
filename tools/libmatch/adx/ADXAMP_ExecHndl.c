typedef struct {
    signed char used;
    signed char stat;
} ADXAMP_OBJ;

void adxamp_extract(ADXAMP_OBJ *amp);

void ADXAMP_ExecHndl(ADXAMP_OBJ *amp) {
    if (amp->stat == 2) {
        adxamp_extract(amp);
    }
}
