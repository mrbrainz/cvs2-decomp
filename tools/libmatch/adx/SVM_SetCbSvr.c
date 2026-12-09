/* svm/SVM_SetCbSvr ee-gcc2.9-991111 -O2 -G0 */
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
s32 SVM_SetCbSvr(s32 svtype, s32 (*func)(void *obj), void *obj)
{
    s32 i;
    SVM_CB *cb;

    SVM_Lock();
    for (i = 0; i < 4; i++) {
        cb = &D_005524E0[svtype][i];
        if (cb->func == 0) {
            cb->func = func;
            cb->obj = obj;
            break;
        }
    }
    if (i == 4) SVM_CallErr1("1051001:SVM_SetCbSvr:too many server function");
    SVM_Unlock();
    if (i == 4) return -1;
    return i;
}
