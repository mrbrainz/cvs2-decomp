/* sjrmt/SJMEM_CreateRmt — ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;

s32 DTX_CallUrpc(s32 fn, void *in_buf, s32 in_len, void *out_buf, s32 out_len);
extern s32 D_005522C0[];
extern s32 D_005523C0[];

s32 SJMEM_CreateRmt(s32 data, s32 bsize) {
    D_005522C0[0] = data;
    D_005522C0[1] = bsize;
    DTX_CallUrpc(0x21, D_005522C0, 2, D_005523C0, 1);
    return D_005523C0[0];
}
