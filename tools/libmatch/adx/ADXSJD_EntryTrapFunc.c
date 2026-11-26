/* adxsjd/ADXSJD_EntryTrapFunc */
typedef int s32;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))

void ADXSJD_EntryTrapFunc(void *arg0, s32 arg1, s32 arg2) {
    M2C_FIELD(arg0, s32 *, 0x48) = arg1;
    M2C_FIELD(arg0, s32 *, 0x4C) = arg2;
}
