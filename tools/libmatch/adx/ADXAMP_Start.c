typedef struct {
    signed char used;
    signed char stat;
    signed char maxnch;
    char pad[0x11];
    int amp[6];
    int unk2C;
} ADXAMP_OBJ;

void ADXAMP_Start(ADXAMP_OBJ *amp) {
    int i;
    for (i = 0; i < amp->maxnch; i++) {
        amp->amp[i] = 0;
    }
    amp->unk2C = 0;
    amp->stat = 2;
}
