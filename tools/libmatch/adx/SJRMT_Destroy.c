typedef int s32;

s32 DTX_CallUrpc(s32 fn, void *in_buf, s32 in_len, void *out_buf, s32 out_len);
extern s32 D_005522C0;

void SJRMT_Destroy(s32 rmt) {
    D_005522C0 = rmt;
    DTX_CallUrpc(0x23, &D_005522C0, 1, 0, 0);
}
