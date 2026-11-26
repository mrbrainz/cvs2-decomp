/* sjrmt/SJRMT_GetNumData — ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;

s32 DTX_CallUrpc(s32 fn, void *in_buf, s32 in_len, void *out_buf, s32 out_len);
extern s32 D_005522C0[];
extern s32 D_005523C0[];

s32 SJRMT_GetNumData(s32 rmt, s32 id) {
    D_005522C0[0] = rmt;
    D_005522C0[1] = id;
    DTX_CallUrpc(0x29, D_005522C0, 2, D_005523C0, 1);
    return D_005523C0[0];
}
