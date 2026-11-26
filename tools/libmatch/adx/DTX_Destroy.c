/* dtx/DTX_Destroy */
typedef int s32;
typedef s32 M2C_UNK;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))

M2C_UNK dtx_destroy_rmt(s32);                       /* extern */
M2C_UNK memset(void *, M2C_UNK, M2C_UNK);           /* extern */

void DTX_Destroy(void *arg0) {
    dtx_destroy_rmt(M2C_FIELD(arg0, s32 *, 4));
    memset(arg0, 0, 0x44);
}
