/* sjrmt/SJUNI_CreateRmt — ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;

s32 DTX_CallUrpc(s32 fn, void *in_buf, s32 in_len, void *out_buf, s32 out_len);
extern s32 D_005522C0[];
extern s32 D_005523C0[];

s32 SJUNI_CreateRmt(s32 wk, s32 wksize, s32 mode) {
    D_005522C0[0] = wk;
    D_005522C0[1] = wksize;
    D_005522C0[2] = mode;
    DTX_CallUrpc(0x22, D_005522C0, 3, D_005523C0, 1);
    return D_005523C0[0];
}
