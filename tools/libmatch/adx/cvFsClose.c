/* cvfscallusrerrfn/cvFsClose */
typedef int s32;
typedef s32 M2C_UNK;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))
#define NULL 0

M2C_UNK cvFsError(M2C_UNK *);                       /* extern */
M2C_UNK releaseCvFsHn(void *);                      /* extern */
extern char D_003D8848[];
extern char D_003D8868[];

void cvFsClose(void *arg0) {
    M2C_UNK (*temp_v0)(s32);

    if (arg0 == NULL) {
        cvFsError(D_003D8848);
        return;
    }
    temp_v0 = M2C_FIELD(M2C_FIELD(arg0, void **, 0), M2C_UNK (**)(s32), 0x14);
    if (temp_v0 != NULL) {
        temp_v0(M2C_FIELD(arg0, s32 *, 4));
        releaseCvFsHn(arg0);
        return;
    }
    cvFsError(D_003D8868);
}
