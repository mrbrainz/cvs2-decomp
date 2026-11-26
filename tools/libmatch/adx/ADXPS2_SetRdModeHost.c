/* adxps2_2F3558/ADXPS2_SetRdModeHost */
typedef int s32;
typedef s32 M2C_UNK;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))
#define NULL 0

M2C_UNK htCiSetOpenMode(s32);                       /* extern */
M2C_UNK htCiSetRootDir(s32);                        /* extern */

void ADXPS2_SetRdModeHost(void *arg0) {
    if (arg0 != NULL) {
        htCiSetOpenMode(M2C_FIELD(arg0, s32 *, 4));
        htCiSetRootDir(M2C_FIELD(arg0, s32 *, 0));
        return;
    }
    htCiSetOpenMode(0);
    htCiSetRootDir(0);
}
