/* svm/SVM_ExecSvrFuncId — ee-gcc2.9-991111 -O2 */
typedef int s32;
typedef unsigned int u32;

typedef struct {
    s32 (*func)(void *obj);
    void *obj;
} SVM_SVRFN;

extern SVM_SVRFN D_005524E0[][4];
extern const char D_003DA3A8[];
extern const char D_003DA3D0[];
void SVM_CallErr1(const char *msg);

s32 SVM_ExecSvrFuncId(s32 svtype, s32 id) {
    s32 ret = 0;
    SVM_SVRFN *fn;

    if ((u32)id >= 4) {
        SVM_CallErr1(D_003DA3A8);
    }
    if (svtype < 0 || id >= 7) {
        SVM_CallErr1(D_003DA3D0);
    }
    fn = &D_005524E0[svtype][id];
    if (fn->func != 0) {
        ret = fn->func(fn->obj);
    }
    return ret;
}
