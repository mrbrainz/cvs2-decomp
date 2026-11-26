typedef int s32;
typedef unsigned int u32;
typedef s32 M2C_UNK;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))

extern M2C_UNK D_00552640;

s32 sceUsbKbSetArrangement(s32 arg0, u32 arg1) {
    if (arg0 >= M2C_FIELD(&D_00552640, s32 *, 0)) {
        return -0xB;
    }
    if (arg1 >= 3U) {
        return -0xC;
    }
    M2C_FIELD(((arg0 * 0x38) + M2C_FIELD(&D_00552640, s32 *, 4)), u32 *, 8) = arg1;
    return 0;
}
