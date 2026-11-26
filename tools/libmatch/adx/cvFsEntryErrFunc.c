typedef int s32;

extern s32 cvfs_errfn;
extern s32 cvfs_errobj;

void cvFsEntryErrFunc(s32 arg0, s32 arg1) {
    if (arg0 == 0) {
        cvfs_errfn = 0;
        cvfs_errobj = 0;
        return;
    }
    cvfs_errfn = arg0;
    cvfs_errobj = arg1;
}
