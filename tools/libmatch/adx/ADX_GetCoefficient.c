/* adx_2ED4A0/ADX_GetCoefficient ee-gcc2.9-991111-01 -O2 -G0 */
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
extern float sqrtf(float);
extern float cosf(float);
void ADX_GetCoefficient(s32 cutoff, s32 sfreq, s16 *k0, s16 *k1) {
    double a, b, c;

    a = sqrtf(2.0f) - cosf((float)(2.0 * 3.14159265358979 * cutoff / sfreq));
    b = sqrtf(2.0f) - 1.0;
    c = (a - sqrtf((float)((a + b) * (a - b)))) / b;
    *k0 = (s16)(c * 2.0 * 4096.0);
    *k1 = (s16)(-c * c * 4096.0);
}
