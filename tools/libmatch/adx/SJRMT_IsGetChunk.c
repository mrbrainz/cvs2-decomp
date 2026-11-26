/* sjrmt/SJRMT_IsGetChunk */
typedef int s32;
typedef s32 M2C_UNK;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))

M2C_UNK DTX_CallUrpc(M2C_UNK, M2C_UNK *, M2C_UNK, M2C_UNK *, M2C_UNK); /* extern */
extern M2C_UNK D_005522C0;
extern M2C_UNK D_005523C0;

s32 SJRMT_IsGetChunk(s32 arg0, s32 arg1, s32 arg2, s32 *arg3) {
    M2C_FIELD(&D_005522C0, s32 *, 0) = arg0;
    M2C_FIELD(&D_005522C0, s32 *, 4) = arg1;
    M2C_FIELD(&D_005522C0, s32 *, 8) = arg2;
    DTX_CallUrpc(0x2A, &D_005522C0, 3, &D_005523C0, 1);
    *arg3 = M2C_FIELD(&D_005523C0, s32 *, 4);
    return M2C_FIELD(&D_005523C0, s32 *, 0);
}
