/* adxb_2EBC28/ADXB_EntryGetWrFunc */
typedef int s32;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))

void ADXB_EntryGetWrFunc(void *arg0, s32 arg1, s32 arg2) {
    M2C_FIELD(arg0, s32 *, 0x88) = arg1;
    M2C_FIELD(arg0, s32 *, 0x8C) = arg2;
}
