/* setlocale/localeconv — ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK _localeconv_r(s32);                         /* extern */
extern s32 _impure_ptr;

s32 localeconv(void) {
    return _localeconv_r(_impure_ptr);
}
