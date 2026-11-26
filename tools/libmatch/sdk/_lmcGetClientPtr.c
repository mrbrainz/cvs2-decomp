typedef int s32;
typedef s32 M2C_UNK;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))

extern char D_003F7000[];
extern M2C_UNK D_003F85C0;
extern M2C_UNK mcRunCmdNo;
extern s32 semaidRegFunc;

M2C_UNK *_lmcGetClientPtr(M2C_UNK **arg0, M2C_UNK **arg1) {
    *arg0 = &D_003F85C0;
    *arg1 = &mcRunCmdNo;
    M2C_FIELD(&D_003F85C0, s32 *, 0x3C) = (s32) semaidRegFunc;
    return D_003F7000;
}
