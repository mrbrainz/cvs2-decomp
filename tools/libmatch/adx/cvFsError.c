/* cvfscallusrerrfn/cvFsError */
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK cvFsCallUsrErrFn(M2C_UNK *, s32, M2C_UNK);  /* extern */
extern M2C_UNK cvfs_errobj;

void cvFsError(s32 arg0) {
    cvFsCallUsrErrFn(&cvfs_errobj, arg0, 0);
}
