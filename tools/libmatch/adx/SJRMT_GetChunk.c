/* sjrmt/SJRMT_GetChunk — ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;

typedef struct {
    char *data;
    s32 len;
} SJCK;

s32 DTX_CallUrpc(s32 fn, void *in_buf, s32 in_len, void *out_buf, s32 out_len);
extern s32 D_005522C0[];
extern s32 D_005523C0[];

void SJRMT_GetChunk(s32 rmt, s32 id, s32 nbyte, SJCK *ck) {
    D_005522C0[0] = rmt;
    D_005522C0[1] = id;
    D_005522C0[2] = nbyte;
    DTX_CallUrpc(0x26, D_005522C0, 3, D_005523C0, 2);
    ck->data = (char *)D_005523C0[0];
    ck->len = D_005523C0[1];
}
