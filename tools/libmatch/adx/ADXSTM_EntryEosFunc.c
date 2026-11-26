/* adxstm/ADXSTM_EntryEosFunc */
typedef int s32;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))

void ADXSTM_EntryEosFunc(void *arg0, s32 arg1, s32 arg2) {
    M2C_FIELD(arg0, s32 *, 0x38) = arg1;
    M2C_FIELD(arg0, s32 *, 0x3C) = arg2;
}
