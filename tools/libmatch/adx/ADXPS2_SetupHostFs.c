/* adxps2_2F3558/ADXPS2_SetupHostFs */
typedef int s32;
typedef s32 M2C_UNK;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))
#define NULL 0

M2C_UNK cvFsAddDev(M2C_UNK *, M2C_UNK *, M2C_UNK);  /* extern */
M2C_UNK cvFsEntryErrFunc(M2C_UNK *, M2C_UNK);       /* extern */
M2C_UNK cvFsSetDefDev(M2C_UNK *);                   /* extern */
M2C_UNK htCiSetOpenMode(s32);                       /* extern */
M2C_UNK htCiSetRootDir(s32);                        /* extern */
extern char D_003F1A28[];
extern M2C_UNK adxps2_err_host;
extern M2C_UNK htCiGetInterface;

void ADXPS2_SetupHostFs(void *arg0) {
    cvFsEntryErrFunc(&adxps2_err_host, 0);
    cvFsAddDev(D_003F1A28, &htCiGetInterface, 0);
    cvFsSetDefDev(D_003F1A28);
    if (arg0 != NULL) {
        htCiSetOpenMode(M2C_FIELD(arg0, s32 *, 4));
        htCiSetRootDir(M2C_FIELD(arg0, s32 *, 0));
        return;
    }
    htCiSetOpenMode(0);
    htCiSetRootDir(0);
}
