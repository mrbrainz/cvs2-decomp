/* adxsjd/ADXSJD_EntryFltFunc */
typedef int s32;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))

void ADXSJD_EntryFltFunc(void *arg0, s32 arg1, s32 arg2) {
    M2C_FIELD(arg0, s32 *, 0x50) = arg1;
    M2C_FIELD(arg0, s32 *, 0x54) = arg2;
}
