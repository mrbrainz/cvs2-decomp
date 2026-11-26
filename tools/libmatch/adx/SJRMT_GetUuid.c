typedef int s32;

s32 DTX_CallUrpc(s32 fn, void *in_buf, s32 in_len, void *out_buf, s32 out_len);
extern s32 D_00552280[4];
extern s32 D_005522C0;
extern s32 D_005523C0[4];

s32 *SJRMT_GetUuid(s32 rmt) {
    D_005522C0 = rmt;
    DTX_CallUrpc(0x24, &D_005522C0, 1, D_005523C0, 4);
    D_00552280[0] = D_005523C0[0];
    D_00552280[1] = D_005523C0[1];
    D_00552280[2] = D_005523C0[2];
    D_00552280[3] = D_005523C0[3];
    return D_00552280;
}
