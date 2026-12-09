/* sceusbkbsetreadmode/sceUsbKbSetReadMode ee-gcc2.9-991111 -O2 -G0 */
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef long s64 __attribute__((mode(DI)));
typedef unsigned long u64 __attribute__((mode(DI)));
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define NULL 0

extern M2C_UNK D_00552640;

s32 sceUsbKbSetReadMode(s32 arg0, u32 arg1) {
    void *temp_v0;

    if (arg0 >= M2C_FIELD(&D_00552640, s32 *, 0)) {
        return -0xB;
    }
    if (arg1 >= 2U) {
        return -0xC;
    }
    temp_v0 = (arg0 * 0x38) + M2C_FIELD(&D_00552640, s32 *, 4);
    if (arg1 != M2C_FIELD(temp_v0, u32 *, 0xC)) {
        M2C_FIELD(temp_v0, s32 *, 0x14) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x2C) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x30) = 0;
        M2C_FIELD(&D_00552640, s32 *, 0x10) = 0;
        M2C_FIELD(temp_v0, s16 *, 0x20) = 0;
    }
    M2C_FIELD(temp_v0, u32 *, 0xC) = arg1;
    return 0;
}
