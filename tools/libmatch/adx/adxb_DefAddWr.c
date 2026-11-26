/* adxb_2EBC28/adxb_DefAddWr */
typedef int s32;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))

void adxb_DefAddWr(void *arg0, s32 unused_arg1, s32 arg2) {
    M2C_FIELD(arg0, s32 *, 0x9C) = (s32) (M2C_FIELD(arg0, s32 *, 0x9C) + arg2);
    M2C_FIELD(arg0, s32 *, 0x98) = (s32) (M2C_FIELD(arg0, s32 *, 0x98) + arg2);
}
