/* sjrmt/SJRMT_UngetChunk — ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;

typedef struct {
    char *data;
    s32 len;
} SJCK;

s32 DTX_CallUrpc(s32 fn, void *in_buf, s32 in_len, void *out_buf, s32 out_len);
extern s32 D_005522C0[];

void SJRMT_UngetChunk(s32 rmt, s32 id, SJCK *ck) {
    D_005522C0[0] = rmt;
    D_005522C0[1] = id;
    D_005522C0[2] = (s32)ck->data;
    D_005522C0[3] = ck->len;
    DTX_CallUrpc(0x27, D_005522C0, 4, 0, 0);
}
