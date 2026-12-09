/* setresult/SetResult_GetLocation ee-gcc2.9-991111 -O2 -G0 */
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

extern u8 *D_005526D8;
extern u8 D_00552780;

s32 SetResult_GetLocation(void) {
    s32 var_a1;
    u8 *var_a0;
    u8 *var_v1;
    u8 temp_v0;

    var_a0 = &D_00552780;
    var_v1 = D_005526D8;
    if (M2C_FIELD(&D_00552780, u8 *, 6) != 0) {
        return -1;
    }
    var_a1 = 6;
    do {
        temp_v0 = *var_a0;
        var_a1 -= 1;
        var_a0 += 1;
        *var_v1 = temp_v0;
        var_v1 += 1;
    } while (var_a1 >= 0);
    return 0;
}
