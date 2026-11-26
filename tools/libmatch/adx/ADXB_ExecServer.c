/* adxb_2EBC28/ADXB_ExecServer — ee-gcc2.9-991111 -O2 -G0 */
typedef short s16;
typedef int s32;

typedef struct {
    s16 used;
    char pad[0xB6];
} ADXB_OBJ;

extern ADXB_OBJ adxb_obj[8];
void ADXB_ExecHndl(ADXB_OBJ *adxb);

void ADXB_ExecServer(void) {
    s32 i;
    ADXB_OBJ *adxb;

    for (i = 0; i < 8; i++) {
        adxb = &adxb_obj[i];
        if (adxb->used == 1) {
            ADXB_ExecHndl(adxb);
        }
    }
}
