/* adxpd/ADXPD_ExecServer — ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;

typedef struct {
    s32 used;
    char pad[0x30];
} ADXPD_OBJ;

extern ADXPD_OBJ adxpd_obj[8];

void ADXPD_ExecHndl(ADXPD_OBJ *adxpd);

void ADXPD_ExecServer(void) {
    s32 i;
    ADXPD_OBJ *adxpd;

    for (i = 0; i < 8; i++) {
        adxpd = &adxpd_obj[i];
        if (adxpd->used == 1) {
            ADXPD_ExecHndl(adxpd);
        }
    }
}
