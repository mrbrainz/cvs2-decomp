/* cvfscallusrerrfn/cvFsStopTr */
typedef int s32;
typedef s32 M2C_UNK;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))
#define NULL 0

M2C_UNK cvFsError(M2C_UNK *);                       /* extern */
extern char D_003D8960[];
extern char D_003D8980[];

void cvFsStopTr(void *arg0) {
    M2C_UNK (*temp_v0)(s32);

    if (arg0 == NULL) {
        cvFsError(D_003D8960);
        return;
    }
    temp_v0 = M2C_FIELD(M2C_FIELD(arg0, void **, 0), M2C_UNK (**)(s32), 0x28);
    if (temp_v0 == NULL) {
        cvFsError(D_003D8980);
        return;
    }
    temp_v0(M2C_FIELD(arg0, s32 *, 4));
}
