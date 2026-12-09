/* cvfscallusrerrfn/cvFsSetDefDev ee-gcc2.9-991111 -O2 -G0 */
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

M2C_UNK cvFsError(M2C_UNK *);                       /* extern */
s32 isExistDev(s32, s32);                           /* extern */
M2C_UNK memcpy(s8 *, s32, s32);                     /* extern */
s32 strlen(s32);                                    /* extern */
M2C_UNK toUpperStr(s32);                            /* extern */
extern M2C_UNK D_003D8740;
extern M2C_UNK D_003D8768;
extern s8 D_0054FED0;

void cvFsSetDefDev(s32 arg0) {
    s32 temp_v0;

    if (arg0 == 0) {
        cvFsError(&D_003D8740);
        return;
    }
    temp_v0 = strlen(arg0);
    if (temp_v0 != 0) {
        toUpperStr(arg0);
        if (isExistDev(arg0, temp_v0) == 1) {
            memcpy(&D_0054FED0, arg0, temp_v0 + 1);
            return;
        }
        cvFsError(&D_003D8768);
        return;
    }
    D_0054FED0 = 0;
}
