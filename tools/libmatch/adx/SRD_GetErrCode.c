typedef int s32;
typedef s32 M2C_UNK;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))

extern M2C_UNK srd_obj;

s32 SRD_GetErrCode(void) {
    return M2C_FIELD(&srd_obj, s32 *, 0x24);
}
