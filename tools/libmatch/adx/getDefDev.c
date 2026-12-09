/* cvfscallusrerrfn/getDefDev ee-gcc2.9-991111 -O2 -G0 */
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

M2C_UNK memcpy(s8 *, s8 *, s32);                    /* extern */
s32 strlen(s8 *);                                   /* extern */
extern s8 D_0054FED0;

void getDefDev(s8 *arg0) {
    s32 temp_a2;

    temp_a2 = strlen(&D_0054FED0);
    if (D_0054FED0 == 0) {
        *arg0 = 0;
        return;
    }
    memcpy(arg0, &D_0054FED0, temp_a2 + 1);
}
