typedef int s32;
typedef s32 M2C_UNK;
#define NULL 0

extern M2C_UNK (*cvfs_errfn)(s32);
extern s32 cvfs_errobj;

void cvFsCallUsrErrFn(void) {
    if (cvfs_errfn != NULL) {
        cvfs_errfn(cvfs_errobj);
    }
}
