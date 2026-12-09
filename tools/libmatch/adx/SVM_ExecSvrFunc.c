/* svm/SVM_ExecSvrFunc ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;
typedef unsigned int u32;
typedef struct {
    s32 (*func)(void *obj);
    void *obj;
} SVM_CB;
extern SVM_CB D_005524E0[][4];
extern void SVM_Lock(void);
extern void SVM_Unlock(void);
extern void SVM_CallErr1(const char *msg);
extern void *memset(void *d, int c, u32 n);
extern u32 strlen(const char *s);
extern char *strncat(char *d, const char *s, u32 n);
extern s32 svm_svr_exec_flag[];
extern s32 svm_exec_cnt[];
s32 SVM_ExecSvrFunc(s32 svtype)
{
    s32 ret = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (D_005524E0[svtype][i].func != 0) {
            svm_svr_exec_flag[svtype] = 1;
            ret |= D_005524E0[svtype][i].func(D_005524E0[svtype][i].obj);
            svm_svr_exec_flag[svtype] = 0;
        }
    }
    svm_exec_cnt[svtype]++;
    return ret;
}
