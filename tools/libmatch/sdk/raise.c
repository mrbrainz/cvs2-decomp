/* init_11A580/raise — ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK _raise_r(s32, s32);                         /* extern */
extern s32 _impure_ptr;

s32 raise(s32 arg0) {
    return _raise_r(_impure_ptr, arg0);
}
