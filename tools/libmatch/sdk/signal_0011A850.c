/* init_11A580/signal_0011A850 — ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK _signal_r(s32, s32, s32);                   /* extern */
extern s32 _impure_ptr;

s32 signal_0011A850(s32 arg0, s32 arg1) {
    return _signal_r(_impure_ptr, arg0, arg1);
}
