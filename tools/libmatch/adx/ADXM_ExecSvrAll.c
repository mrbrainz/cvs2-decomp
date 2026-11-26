typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK SVM_ExecSvrMain();                          /* extern */
M2C_UNK SVM_ExecSvrMwIdle();                        /* extern */
M2C_UNK SVM_ExecSvrUsrIdle();                       /* extern */
M2C_UNK SVM_ExecSvrUsrVsync();                      /* extern */
M2C_UNK SVM_ExecSvrVsync();                         /* extern */

s32 ADXM_ExecSvrAll(void) {
    SVM_ExecSvrUsrVsync();
    SVM_ExecSvrVsync();
    SVM_ExecSvrMain();
    SVM_ExecSvrMwIdle();
    SVM_ExecSvrUsrIdle();
    return 0;
}
