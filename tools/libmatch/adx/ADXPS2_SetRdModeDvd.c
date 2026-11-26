/* adxps2_2F33C0/ADXPS2_SetRdModeDvd */
typedef int s32;
typedef s32 M2C_UNK;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))
#define NULL 0

M2C_UNK dvCiSetRdMode(s32, s32, s32, s32);          /* extern */
M2C_UNK dvCiSetRootDir(s32);                        /* extern */

void ADXPS2_SetRdModeDvd(void *arg0) {
    if (arg0 != NULL) {
        dvCiSetRdMode(M2C_FIELD(arg0, s32 *, 8), M2C_FIELD(arg0, s32 *, 0xC), M2C_FIELD(arg0, s32 *, 0x10), M2C_FIELD(arg0, s32 *, 4));
        dvCiSetRootDir(M2C_FIELD(arg0, s32 *, 0));
        return;
    }
    dvCiSetRdMode(0, 0, 0, 0);
    dvCiSetRootDir(0);
}
