typedef struct {
    signed char used;
    char pad[0x2F];
} ADXAMP_OBJ;

extern ADXAMP_OBJ adxamp_obj[8];
void ADXAMP_ExecHndl(ADXAMP_OBJ *amp);

void ADXAMP_ExecServer(void) {
    int i;
    ADXAMP_OBJ *amp;

    for (i = 0; i < 8; i++) {
        amp = &adxamp_obj[i];
        if (amp->used == 1) {
            ADXAMP_ExecHndl(amp);
        }
    }
}
